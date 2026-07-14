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

    SOCKET client_socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (client_socket == INVALID_SOCKET) {
        print_winsock_error("socket");
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9001);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    std::cout << "UDP client target is 127.0.0.1:9001\n";
    std::cout << "Type text and press Enter. Type quit to exit.\n";

    std::array<char, 1024> buffer{};
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "quit") {
            break;
        }

        const int sent = sendto(
            client_socket,
            line.data(),
            static_cast<int>(line.size()),
            0,
            reinterpret_cast<sockaddr*>(&server_addr),
            sizeof(server_addr));

        if (sent == SOCKET_ERROR) {
            print_winsock_error("sendto");
            break;
        }

        sockaddr_in from_addr{};
        int from_len = sizeof(from_addr);
        const int received = recvfrom(
            client_socket,
            buffer.data(),
            static_cast<int>(buffer.size()),
            0,
            reinterpret_cast<sockaddr*>(&from_addr),
            &from_len);

        if (received == SOCKET_ERROR) {
            print_winsock_error("recvfrom");
            break;
        }

        std::string reply(buffer.data(), buffer.data() + received);
        std::cout << "echo datagram: " << reply << '\n';
    }

    closesocket(client_socket);
    return 0;
}
