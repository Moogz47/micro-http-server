Micro HTTP/1.1 Server (C)

## Project Overview

This project is a custom lightweight HTTP/1.1 server built in C using the Berkeley Socket API. The server handles client requests, parses HTTP messages, and serves static files from a local directory.

## Features

* TCP socket communication
* HTTP request parsing (GET requests)
* Dynamic file serving from `/www` directory
* Content-Type handling (HTML, CSS, JS, images)
* 404 Not Found error handling
* Multiple request handling using a loop

## Technologies Used

* C Programming Language
* Berkeley Socket API
* GCC Compiler

## How to Run

### 1. Compile

```bash
gcc src/server.c -o server.exe -lws2_32
```

### 2. Run

```bash
./server.exe
```

### 3. Open in Browser

```
http://localhost:8080
```

## Project Structure

```
micro-http-server/
├── server.exe
├── src/
│   └── server.c
└── www/
    ├── index.html
    └── style.css
```

## How It Works

* The server listens on port 8080
* Accepts incoming client connections
* Parses HTTP request method and path
* Maps requested path to local files
* Sends HTTP response with headers and file content
* Returns 404 if file is not found

## Example Request

```
GET /index.html HTTP/1.1
```

## Example Response

```
HTTP/1.1 200 OK
Content-Type: text/html
Content-Length: ...
```

## Author

Julila Mpesha

## Course

CPAN226 – Network Programming
