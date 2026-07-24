#pragma once

#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/epoll.h>
#include <netinet/in.h>
#include <thread>
#include <sstream>
#include <cerrno>
#include <iostream>
#include "cws_string.h"
#include "cws_file.h"
#include "CwebServErrno.h"
#include "CwebServHandler.h"
#include "thread_pool.h"

using namespace std;

#define QUANTITY 20000
#define QUANTITY_pool 500
#define QUANTITY_epoll 1000
#define epoll_timeout -1
#define WEB_APP string tail, body_content data, string method, map<string, string> headers, map<string, string> cookie

// Utility function to convert thread ID to string representation
inline std::string getThreadIdOfString(const std::thread::id &id) {
    std::stringstream sin;
    sin << id;
    return sin.str();
}

// Custom C++ Web Server Class using Linux Epoll I/O multiplexing
class CwebServ {
public:
    // Constructor specifying server listen address and port
    CwebServ(string addr_s, int port) {
        SERVER_ADDRESS = addr_s;
        PORT = port;
        set_port_addr = true;
    }

    // Add HTTP route handler endpoint
    // route_: URI path pattern
    // app: Handler function
    // type: 1: Exact match, 2: Prefix match with argument count, 3: General prefix
    template <typename F>
    void add_app(string route_, F &&app, int type, int num = 0) {
        web_app adding;
        adding.app_ = app;
        Route.insert(route_, adding, type, num);
    }

    // Start HTTP Web Server loop
    void start() {
        if (!set_port_addr) {
            PORT = 80;
            SERVER_ADDRESS = "0.0.0.0";
        }
        ThreadPool pool(QUANTITY_pool);
        cout << "Server running at " << SERVER_ADDRESS << ":" << PORT << endl;
        errno_check();

        serverSock = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0);
        server.sin_family = AF_INET;
        server.sin_port = htons(PORT);
        server.sin_addr.s_addr = inet_addr(SERVER_ADDRESS.c_str());

        int SO_REUSEADDR_state = 1, alive = 1;
        setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR, &SO_REUSEADDR_state, sizeof(SO_REUSEADDR_state));
        setsockopt(serverSock, SOL_SOCKET, SO_KEEPALIVE, &alive, sizeof(alive));
        cout << "Socket initialization complete." << endl;

        epollfd = epoll_create(QUANTITY_epoll);
        epoll_event epoll_event_serv;
        epoll_event_serv.events = EPOLLIN | EPOLLET;
        epoll_event_serv.data.fd = serverSock;

        if (epoll_ctl(epollfd, EPOLL_CTL_ADD, serverSock, &epoll_event_serv) == -1) {
            errno_check();
            return;
        }
        cout << "Epoll instance initialized." << endl;

        if (bind(serverSock, (sockaddr *)&server, sizeof(server)) == -1) {
            errno_check();
            return;
        }
        if (listen(serverSock, QUANTITY) == -1) {
            errno_check();
            return;
        }
        cout << "Listening for incoming HTTP requests..." << endl;

        response_headers["type"] = "HTTP/1.1";
        response_headers["code"] = "200 OK";
        response_headers["content-type"] = "text/html; charset=utf-8";

        while (true) {
            int epoll_ret = epoll_wait(epollfd, epoll_event_list, QUANTITY_epoll, epoll_timeout);
            if (epoll_ret <= 0) {
                errno_check();
                continue;
            }
            for (int i = 0; i < epoll_ret; i++) {
                if ((epoll_event_list[i].events & EPOLLERR) || 
                    (epoll_event_list[i].events & EPOLLHUP) || 
                    !(epoll_event_list[i].events & EPOLLIN)) {
                    close_sock(epoll_event_list[i].data.fd);
                } else if (epoll_event_list[i].data.fd == serverSock) {
                    pool.enqueue(add_sock);
                } else {
                    errno_check("s1");
                    pool.enqueue(&CwebServ::handle, this, connection[epoll_event_list[i].data.fd].addrClient, (int)epoll_event_list[i].data.fd);
                }
            }
        }
    }

private:
    sockaddr_in server;
    epoll_event epoll_event_list[QUANTITY_epoll];
    string SERVER_ADDRESS;
    int PORT;
    bool set_port_addr = false;

    void handle(sockaddr_in addrClient, int sockConn) {
        errno_check("h1");
        handle_handle(addrClient, sockConn);
    }
};
