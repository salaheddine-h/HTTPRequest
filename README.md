# HTTPRequest

A non-blocking HTTP/1.1 server/engine written in C++98, using `poll()` I/O multiplexing to serve many clients in a single process.

## Overview

This project implements an HTTP server from scratch (42 Webserv-style project). The networking layer is built on sockets (`socket`, `bind`, `listen`, `accept`, `recv`) with non-blocking file descriptors, and the engine drives everything through a `poll()` loop. Once a request is parsed into a structured `HttpRequest` object, it is routed to the matching location configuration and dispatched to the appropriate method handler.

## Features

- Non-blocking I/O with `poll()` multiplexing for simultaneous clients
- HTTP methods: `GET`, `POST`, and `DELETE`
- Static file serving with MIME type detection and directory handling
- File uploads, including `multipart/form-data`
- CGI execution for dynamic content
- Configuration file parsing (`conf.conf`) with server and location blocks, including validation
- Custom error pages and structured error responses (400, 403, 404, 405, 411, 413, 500, and more)
- Signal handling for clean shutdown

## Tech Stack

- C++98
- TCP/IP sockets
- `poll()` for I/O multiplexing
- CGI
- Makefile build system

## Build / Run

```bash
make
./HTTPRequest
```

Server and location settings are defined in `conf.conf` (see also the example configuration under `multiplexing/`). Other Makefile targets: `make clean`, `make fclean`, and `make re`.

## Project Structure

```text
.
├── Makefile
├── main.cpp          # Entry point: server setup and event loop
├── conf.conf         # Server configuration
├── include/          # Headers (request, routing, methods, CGI, upload)
├── src/              # Request handling, routing and method implementations
├── multiplexing/     # Poll-based engine, config parsing and CGI handling
├── uploads/          # Uploaded files
├── www/              # Web root content
└── www2/             # Additional web root content
```

## What I Learned

- Building a non-blocking, event-driven server with `poll()`
- Parsing raw HTTP requests and configuration files into structured objects
- Routing requests to location blocks and dispatching by HTTP method
- Handling uploads, CGI, and error responses correctly and safely

## Author

**Salaheddine Hali** — 1337 Coding School (42 Network)

- Portfolio: https://salaheddine-hali.pages.dev
- LinkedIn: https://www.linkedin.com/in/salaheddine-hali
