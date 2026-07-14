#pragma once

#ifndef _WIN32
#error "This tutorial currently targets Windows Winsock. Ask Codex to add a Linux version if needed."
#endif

#include <winsock2.h>

#include <iostream>

class WinsockGuard {
public:
    WinsockGuard() {
        WSADATA data{};
        const int rc = WSAStartup(MAKEWORD(2, 2), &data);
        if (rc != 0) {
            std::cerr << "WSAStartup failed: " << rc << '\n';
            ok_ = false;
        }
    }

    ~WinsockGuard() {
        if (ok_) {
            WSACleanup();
        }
    }

    bool ok() const {
        return ok_;
    }

    WinsockGuard(const WinsockGuard&) = delete;
    WinsockGuard& operator=(const WinsockGuard&) = delete;

private:
    bool ok_ = true;
};

inline void print_winsock_error(const char* where) {
    std::cerr << where << " failed, WSAGetLastError=" << WSAGetLastError() << '\n';
}
