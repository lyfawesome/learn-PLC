#define WIN32_LEAN_AND_MEAN

#include <winsock2.h>
#include <ws2tcpip.h>

#include <array>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "../src/common/frame_protocol.h"
#include "../src/common/winsock_guard.h"

namespace {

bool send_all(SOCKET s, const std::vector<std::uint8_t>& bytes) {
    std::size_t total = 0;
    while (total < bytes.size()) {
        const int sent = send(
            s,
            reinterpret_cast<const char*>(bytes.data() + total),
            static_cast<int>(bytes.size() - total),
            0);
        if (sent == SOCKET_ERROR) {
            print_winsock_error("send");
            return false;
        }
        total += static_cast<std::size_t>(sent);
    }
    return true;
}

std::vector<std::uint8_t> handle_request(const Frame& request) {
    switch (request.command) {
    case Command::ReadTemperature:
        return make_frame(Command::ReadTemperature, text_payload("temperature=36.5C"));

    case Command::SetMotorSpeed: {
        const std::string speed = payload_to_text(request.payload);
        return make_frame(Command::SetMotorSpeed, text_payload("motor_speed_set=" + speed));
    }

    case Command::ReadAlarmStatus:
        return make_frame(Command::ReadAlarmStatus, text_payload("alarm=none"));

    default:
        return make_frame(Command::Error, text_payload("unknown_command"));
    }
}

} // namespace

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
    server_addr.sin_port = htons(9100);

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

    std::cout << "Mock industrial device listening on 0.0.0.0:9100\n";
    SOCKET client_socket = accept(listen_socket, nullptr, nullptr);
    if (client_socket == INVALID_SOCKET) {
        print_winsock_error("accept");
        closesocket(listen_socket);
        return 1;
    }

    FrameParser parser;
    std::array<std::uint8_t, 7> buffer{};
    while (true) {
        const int received = recv(
            client_socket,
            reinterpret_cast<char*>(buffer.data()),
            static_cast<int>(buffer.size()),
            0);

        if (received > 0) {
            parser.append(buffer.data(), static_cast<std::size_t>(received));

            Frame request;
            while (parser.next(request)) {
                std::cout << "request command=0x" << std::hex
                          << static_cast<int>(static_cast<std::uint8_t>(request.command))
                          << std::dec << ", payload=" << payload_to_text(request.payload) << '\n';

                const auto response = handle_request(request);
                if (!send_all(client_socket, response)) {
                    closesocket(client_socket);
                    closesocket(listen_socket);
                    return 1;
                }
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
