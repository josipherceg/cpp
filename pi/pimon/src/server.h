#pragma once

// Answers GET /status with the current values as JSON, until the program is stopped.
// Listens on 127.0.0.1 only, so other computers reach it through nginx.
void serve(int port);
