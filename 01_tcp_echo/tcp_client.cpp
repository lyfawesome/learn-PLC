#define WIN32_LEAN_AND_MEAN

#include <winsock2.h>
#include <ws2tcpip.h>

#include <array>
#include <iostream>
#include <string>

#include "../src/common/winsock_guard.h"

int main() {
    WinsockGuard winsock;
    if (!winsock.ok()) {
        return 1;
    }

    SOCKET client_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (client_socket == INVALID_SOCKET) {
        print_winsock_error("socket");
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9000);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(client_socket, reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) == SOCKET_ERROR) {
        print_winsock_error("connect");
        closesocket(client_socket);
        return 1;
    }

    std::cout << "Connected to TCP server 127.0.0.1:9000\n";
    std::cout << "Type text and press Enter. Type quit to exit.\n";

    std::array<char, 1024> buffer{};
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "quit") {
            break;
        }

        const int sent = send(client_socket, line.data(), static_cast<int>(line.size()), 0);
        if (sent == SOCKET_ERROR) {
            print_winsock_error("send");
            break;
        }

        std::cout<<"send byte length :"<< sent << '\n';

        const int received = recv(client_socket, buffer.data(), static_cast<int>(buffer.size()), 0);
        if (received > 0) {
            std::string reply(buffer.data(), buffer.data() + received);
            std::cout << "echo: " << reply << '\n';
        } else if (received == 0) {
            std::cout << "Server closed the connection.\n";
            break;
        } else {
            print_winsock_error("recv");
            break;
        }
    }

    closesocket(client_socket);
    return 0;
}
