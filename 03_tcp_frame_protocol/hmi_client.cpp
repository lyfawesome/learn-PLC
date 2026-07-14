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

bool receive_one_frame(SOCKET s, Frame& frame) {
    FrameParser parser;
    std::array<std::uint8_t, 4> buffer{};

    while (true) {
        const int received = recv(
            s,
            reinterpret_cast<char*>(buffer.data()),
            static_cast<int>(buffer.size()),
            0);

        if (received > 0) {
            parser.append(buffer.data(), static_cast<std::size_t>(received));
            if (parser.next(frame)) {
                return true;
            }
        } else if (received == 0) {
            std::cout << "Server closed the connection.\n";
            return false;
        } else {
            print_winsock_error("recv");
            return false;
        }
    }
}

void print_menu() {
    std::cout << "\nCommands:\n"
              << "  1 - read temperature\n"
              << "  2 - set motor speed\n"
              << "  3 - read alarm status\n"
              << "  q - quit\n"
              << "> ";
}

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

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9100);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(client_socket, reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) == SOCKET_ERROR) {
        print_winsock_error("connect");
        closesocket(client_socket);
        return 1;
    }

    std::cout << "Connected to mock industrial device 127.0.0.1:9100\n";

    std::string choice;
    while (true) {
        print_menu();
        if (!std::getline(std::cin, choice) || choice == "q") {
            break;
        }

        std::vector<std::uint8_t> request;
        if (choice == "1") {
            request = make_frame(Command::ReadTemperature, {});
        } else if (choice == "2") {
            std::cout << "speed rpm> ";
            std::string speed;
            std::getline(std::cin, speed);
            request = make_frame(Command::SetMotorSpeed, text_payload(speed));
        } else if (choice == "3") {
            request = make_frame(Command::ReadAlarmStatus, {});
        } else {
            std::cout << "Unknown menu choice.\n";
            continue;
        }

        if (!send_all(client_socket, request)) {
            break;
        }

        Frame response;
        if (!receive_one_frame(client_socket, response)) {
            break;
        }

        std::cout << "response command=0x" << std::hex
                  << static_cast<int>(static_cast<std::uint8_t>(response.command))
                  << std::dec << ", payload=" << payload_to_text(response.payload) << '\n';
    }

    closesocket(client_socket);
    return 0;
}
