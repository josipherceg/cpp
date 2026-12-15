#include "server.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include "reading.h"

// Owns a socket and closes it automatically (RAII), like ifstream does with a file.
class Socket {
public:
    explicit Socket(int fd) : fd_(fd) {}
    ~Socket() { if (fd_ >= 0) close(fd_); }

    Socket(const Socket&) = delete;  // one owner per socket
    Socket& operator=(const Socket&) = delete;

    int fd() const { return fd_; }

private:
    int fd_;
};

[[noreturn]] static void fail(const std::string& what) {
    throw std::runtime_error(what + ": " + std::strerror(errno));
}

static std::string toJson(const Reading& r) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(1)
        << "{\"cpu_temp_c\": " << r.temp
        << ", \"uptime_hours\": " << r.uptime
        << ", \"memory_available_mb\": " << r.available
        << ", \"memory_total_mb\": " << r.total << "}\n";
    return out.str();
}

static std::string makeResponse(const std::string& status, const std::string& body) {
    std::ostringstream out;
    out << "HTTP/1.1 " << status << "\r\n"
        << "Content-Type: application/json\r\n"
        << "Content-Length: " << body.size() << "\r\n"
        << "Cache-Control: no-store\r\n"  // always ask for fresh values
        << "Connection: close\r\n"
        << "\r\n"  // an empty line separates the headers from the body
        << body;
    return out.str();
}

// Reads until the empty line that ends the headers. Gives up on slow or huge requests.
static std::string readRequest(int fd) {
    std::string request;
    char buffer[1024];
    while (request.find("\r\n\r\n") == std::string::npos && request.size() < 16384) {
        ssize_t n = recv(fd, buffer, sizeof buffer, 0);
        if (n <= 0) break;  // closed, timed out or failed
        request.append(buffer, n);
    }
    return request;
}

static std::string answer(const std::string& request) {
    // The first line looks like "GET /status HTTP/1.1"
    std::istringstream in(request);
    std::string method, path;
    in >> method >> path;

    if (path != "/status") return makeResponse("404 Not Found", "{\"error\": \"not found\"}\n");
    if (method != "GET") return makeResponse("405 Method Not Allowed", "{\"error\": \"use GET\"}\n");
    try {
        return makeResponse("200 OK", toJson(takeReading()));
    } catch (const std::exception& e) {
        std::cerr << "pimon: " << e.what() << std::endl;
        return makeResponse("500 Internal Server Error", "{\"error\": \"cannot read values\"}\n");
    }
}

static void sendAll(int fd, const std::string& data) {
    size_t sent = 0;
    while (sent < data.size()) {  // send may take only part of the data
        // MSG_NOSIGNAL: get an error, not a deadly SIGPIPE, if the client has gone away
        ssize_t n = send(fd, data.data() + sent, data.size() - sent, MSG_NOSIGNAL);
        if (n <= 0) return;
        sent += n;
    }
}

void serve(int port) {
    Socket listener(socket(AF_INET, SOCK_STREAM, 0));
    if (listener.fd() < 0) fail("socket");

    // Lets us restart right away, without waiting for old connections to time out
    int yes = 1;
    setsockopt(listener.fd(), SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);  // network byte order
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);  // 127.0.0.1
    if (bind(listener.fd(), reinterpret_cast<sockaddr*>(&address), sizeof address) < 0)
        fail("bind to port " + std::to_string(port));
    if (listen(listener.fd(), 16) < 0) fail("listen");

    std::cout << "listening on 127.0.0.1:" << port << std::endl;

    while (true) {  // one client at a time is enough here
        Socket client(accept(listener.fd(), nullptr, nullptr));
        if (client.fd() < 0) {
            if (errno == EINTR || errno == ECONNABORTED) continue;
            fail("accept");
        }
        // Don't let a client that sends or reads nothing block everyone else
        timeval timeout{};
        timeout.tv_sec = 2;
        setsockopt(client.fd(), SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof timeout);
        setsockopt(client.fd(), SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof timeout);

        sendAll(client.fd(), answer(readRequest(client.fd())));
    }  // client closes here, at the end of each round
}
