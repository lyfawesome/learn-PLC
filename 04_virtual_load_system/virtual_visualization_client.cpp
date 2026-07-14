#define WIN32_LEAN_AND_MEAN

#include <winsock2.h>
#include <ws2tcpip.h>

#include <array>
#include <iostream>
#include <string>

#include "../src/common/winsock_guard.h"

namespace {

constexpr int kSnapshotsToPrint = 10;

} // namespace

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

    sockaddr_in controller_addr{};
    controller_addr.sin_family = AF_INET;
    controller_addr.sin_port = htons(9200);
    if (inet_pton(AF_INET, "127.0.0.1", &controller_addr.sin_addr) != 1) {
        std::cerr << "Invalid virtual controller IP address.\n";
        closesocket(client_socket);
        return 1;
    }

    if (connect(client_socket, reinterpret_cast<sockaddr*>(&controller_addr), sizeof(controller_addr)) == SOCKET_ERROR) {
        print_winsock_error("connect");
        closesocket(client_socket);
        return 1;
    }

    std::cout << "Connected to virtual controller 127.0.0.1:9200\n";
    std::cout << "The client receives 10 data snapshots that a future 3D view will render.\n";

    std::array<char, 2048> buffer{};
    std::string pending;
    int snapshots_printed = 0;
    while (snapshots_printed < kSnapshotsToPrint) {
        const int received = recv(client_socket, buffer.data(), static_cast<int>(buffer.size()), 0);
        if (received <= 0) {
            if (received == SOCKET_ERROR) {
                print_winsock_error("recv");
            }
            break;
        }

        pending.append(buffer.data(), static_cast<std::size_t>(received));
        while (snapshots_printed < kSnapshotsToPrint) {
            const std::size_t line_end = pending.find('\n');
            if (line_end == std::string::npos) {
                break;
            }

            const std::string snapshot = pending.substr(0, line_end);
            pending.erase(0, line_end + 1);
            ++snapshots_printed;
            std::cout << "snapshot " << snapshots_printed << ": " << snapshot << '\n';
        }
    }

    closesocket(client_socket);
    return 0;
}
