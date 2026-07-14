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

    SOCKET server_socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (server_socket == INVALID_SOCKET) {
        print_winsock_error("socket");
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(9001);

    if (bind(server_socket, reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) == SOCKET_ERROR) {
        print_winsock_error("bind");
        closesocket(server_socket);
        return 1;
    }

    std::cout << "UDP server listening on 0.0.0.0:9001\n";

    std::array<char, 1024> buffer{};
    while (true) {
        sockaddr_in client_addr{};
        int client_len = sizeof(client_addr);
        const int received = recvfrom(
            server_socket,
            buffer.data(),
            static_cast<int>(buffer.size()),
            0,
            reinterpret_cast<sockaddr*>(&client_addr),
            &client_len);

        if (received == SOCKET_ERROR) {
            print_winsock_error("recvfrom");
            break;
        }

        char client_ip[INET_ADDRSTRLEN]{};
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));
        std::string text(buffer.data(), buffer.data() + received);
        std::cout << "recv datagram from " << client_ip << ':' << ntohs(client_addr.sin_port)
                  << ", " << received << " bytes: " << text << '\n';

        const int sent = sendto(
            server_socket,
            buffer.data(),
            received,
            0,
            reinterpret_cast<sockaddr*>(&client_addr),
            client_len);

        if (sent == SOCKET_ERROR) {
            print_winsock_error("sendto");
            break;
        }
    }

    closesocket(server_socket);
    return 0;
}
