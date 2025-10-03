#  Multithreaded Web Server in C

A fully functional **HTTP/1.1 multithreaded web server** built from scratch in C, designed to handle multiple client connections concurrently using a **thread pool**.  
This project demonstrates practical systems programming skills including **networking, concurrency, rate limiting**, and basic HTTP handling — similar to real backend infrastructure at scale.

---

##  Overview

This project implements a simple yet powerful HTTP server that:
- Listens on a TCP socket  
- Parses HTTP requests (GET)  
- Uses a **thread pool** to handle multiple clients concurrently  
- Serves static files from a `public/` directory  
- Exposes useful endpoints like `/metrics` for observability  
- Includes a **per-IP token bucket rate limiter** to handle abuse

It’s lightweight, dependency-free, and built using only the standard C library and POSIX sockets.

---

##  Features

-  **Multithreaded** — uses a fixed-size worker pool for efficiency  
-  **Socket Programming** — handles low-level TCP connections  
-  **Static File Serving** — serves files from `public/` folder (like `/index.html`)  
-  **/metrics Endpoint** — exposes uptime and total request count  
-  **Rate Limiting** — per-IP token bucket limiter to prevent abuse  
-  **/compute Endpoint** — demo route that calculates Fibonacci to show CPU isolation  
-  **Graceful Shutdown** — handles `Ctrl+C` and cleans up worker threads

---

## 🛠 How It Works

1. **Server Initialization**  
   - Creates a TCP socket, binds to a port, and starts listening.  
   - Initializes a worker thread pool.  

2. **Accepting Clients**  
   - Main thread accepts new client connections.  
   - Each client socket is submitted as a job to the thread pool.

3. **Request Handling**  
   - Worker threads parse the HTTP request.  
   - Routes are matched:
     - `/` → serves `public/index.html`
     - `/hello` → returns a hello message
     - `/metrics` → shows uptime & total requests
     - `/compute?task=fib&n=35` → demo CPU endpoint

4. **Response**  
   - Appropriate HTTP response is constructed and sent back.

---

##  Installation

Make sure you're on a Linux environment or **WSL (Windows Subsystem for Linux)**.

```bash
# Install build tools if not already installed
sudo apt update
sudo apt install build-essential
Then clone to the repo Example : git clone https://github.com/KirtanPatel30multithread-web-server.git then go to cd multithread-web-server

How to Run
# Build the server
make

# Run the server on port 8080
./server 8080


You should see soemthing like this:
Listening on http://localhost:8080
Now open your browser and visit:

 http://localhost:8080
 — static page

 http://localhost:8080/hello
 — hello message

 http://localhost:8080/metrics
 — server metrics

 http://localhost:8080/compute?task=fib&n=35
 — Fibonacci example

To stop the server:

Ctrl + C
You’ll see:

Graceful shutdown complete.
##  Importance & Real-World Use

This project is more than just a simple web server — it’s a **practical demonstration of how backend systems work under the hood**.  

Modern companies like Google, Meta, and Amazon rely on similar low-level components to serve billions of requests every day. By building this from scratch, I’ve implemented the **core concepts behind real production systems**:

- **Networking Fundamentals** — Understanding TCP/IP and socket programming provides a strong foundation for scalable backend development.  
-**Concurrency & Threading** — The thread pool model mimics how modern servers handle thousands of clients simultaneously without blocking.  
- **HTTP Protocol Implementation** — Manually parsing and responding to HTTP requests reinforces how web frameworks (like Flask, Express, or Spring) work internally.  
- **Rate Limiting & Routing** — Shows how to protect systems from abuse and organize request handling efficiently.  
-  **System Design Principles** — Graceful shutdown, worker pools, metrics, and lightweight static file serving reflect real-world service infrastructure.

###  **Why It’s Useful**
-  Great for understanding how browsers and servers communicate at the lowest level.  
-  Ideal as a base for experimenting with networking, HTTP extensions, or security (like adding HTTPS).  

