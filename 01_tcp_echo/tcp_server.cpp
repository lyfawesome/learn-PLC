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

    SOCKET listen_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listen_socket == INVALID_SOCKET) {
        print_winsock_error("socket");
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(9000);

    if (bind(listen_socket, reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) == SOCKET_ERROR) {
        print_winsock_error("bind");
        closesocket(listen_socket);
        return 1;
    }

    if (listen(listen_socket, SOMAXCONN) == SOCKET_ERROR) {
        print_winsock_error("listen");
        closesocket(listen_socket);
        return 1;
    }

    std::cout << "TCP server listening on 0.0.0.0:9000\n";
    std::cout << "Waiting for one client...\n";

    sockaddr_in client_addr{};
    int client_len = sizeof(client_addr);
    SOCKET client_socket = accept(listen_socket, reinterpret_cast<sockaddr*>(&client_addr), &client_len);
    if (client_socket == INVALID_SOCKET) {
        print_winsock_error("accept");
        closesocket(listen_socket);
        return 1;
    }

    char client_ip[INET_ADDRSTRLEN]{};
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));
    std::cout << "Client connected from " << client_ip << ':' << ntohs(client_addr.sin_port) << "\n";

    std::array<char, 1024> buffer{};
    std::cout<<"buffer[0] = "<<buffer[0]<<'\n';
    std::cout<<"buffer[10] = "<<buffer[10]<<'\n';
    std::cout<<"buffer[100] = "<<buffer[100]<<'\n';
    std::cout<<"buffer[1000] = "<<buffer[1000]<<'\n';
    while (true) {
        const int received = recv(client_socket, buffer.data(), static_cast<int>(buffer.size()), 0);
        if (received > 0) {
            std::string text(buffer.data(), buffer.data() + received);
            std::cout << "recv " << received << " bytes: " << text << '\n';

            const int sent = send(client_socket, buffer.data(), received, 0);
            if (sent == SOCKET_ERROR) {
                print_winsock_error("send");
                break;
            }
        } else if (received == 0) {
            std::cout << "Client closed the connection.\n";
            break;
        } else {
            print_winsock_error("recv");
            break;
        }
    }

    closesocket(client_socket);
    closesocket(listen_socket);
    return 0;
}
