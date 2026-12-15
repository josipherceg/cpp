# Runs on the Pi (from the Mac: scripts/pi.sh build)
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -MMD -MP

SRCS := $(wildcard src/*.cpp)
OBJS := $(SRCS:src/%.cpp=build/%.o)

pimon: $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build:
	mkdir -p $@

clean:
	rm -rf build pimon

# The targets below need root. Build first, as a normal user.
SERVICES   := pimon pimon-web
NGINX_SITE := /etc/nginx/sites-available/default

install:
	install -m 755 pimon /usr/local/bin/pimon
	install -m 644 $(SERVICES:=.service) /etc/systemd/system/
	systemctl daemon-reload
	systemctl enable $(SERVICES)
	systemctl restart $(SERVICES)

# Needed once: adds one include line to the nginx site (the old file is kept as default.bak)
install-nginx:
	install -m 644 nginx/pimon.conf /etc/nginx/snippets/pimon.conf
	grep -q 'snippets/pimon.conf' $(NGINX_SITE) || \
		sed -i.bak '/^[[:space:]]*server_name _;/a include snippets/pimon.conf;' $(NGINX_SITE)
	nginx -t
	systemctl reload nginx

uninstall:
	systemctl disable --now $(SERVICES)
	rm -f /usr/local/bin/pimon $(SERVICES:%=/etc/systemd/system/%.service)
	systemctl daemon-reload
	sed -i '/snippets\/pimon.conf/d' $(NGINX_SITE)
	rm -f /etc/nginx/snippets/pimon.conf
	nginx -t
	systemctl reload nginx

# Rebuild a file when a header it includes changes (written by -MMD)
-include $(OBJS:.o=.d)

.PHONY: clean install install-nginx uninstall
