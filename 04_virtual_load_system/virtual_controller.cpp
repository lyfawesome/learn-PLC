#define WIN32_LEAN_AND_MEAN

#include <winsock2.h>
#include <ws2tcpip.h>

#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>

#include "../src/common/winsock_guard.h"

namespace {

constexpr std::size_t kChannelCount = 16;
constexpr auto kSamplePeriod = std::chrono::milliseconds(20);

bool send_all(SOCKET socket, const std::string& text) {
    std::size_t total = 0;
    while (total < text.size()) {
        const int sent = send(
            socket,
            text.data() + total,
            static_cast<int>(text.size() - total),
            0);
        if (sent == SOCKET_ERROR) {
            return false;
        }
        total += static_cast<std::size_t>(sent);
    }
    return true;
}

std::string make_snapshot(std::uint64_t sequence, std::uint64_t time_ms) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2);
    out << "seq=" << sequence << ";time_ms=" << time_ms << ";force_N=[";

    const double phase = static_cast<double>(sequence) * 0.08;
    for (std::size_t channel = 0; channel < kChannelCount; ++channel) {
        const double offset = static_cast<double>(channel) * 0.23;
        const double force_n = 12000.0 + 1800.0 * std::sin(phase + offset);
        out << force_n << (channel + 1 == kChannelCount ? "]" : ",");
    }

    out << ";displacement_mm=[";
    for (std::size_t channel = 0; channel < kChannelCount; ++channel) {
        const double offset = static_cast<double>(channel) * 0.23;
        const double displacement_mm = 10.0 + 2.5 * std::cos(phase + offset);
        out << displacement_mm << (channel + 1 == kChannelCount ? "]\n" : ",");
    }
    return out.str();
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
    server_addr.sin_port = htons(9200);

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

    std::cout << "Virtual controller listening on 0.0.0.0:9200\n";
    std::cout << "It publishes 16 force/displacement channels at 50 Hz.\n";

    SOCKET client_socket = accept(listen_socket, nullptr, nullptr);
    if (client_socket == INVALID_SOCKET) {
        print_winsock_error("accept");
        closesocket(listen_socket);
        return 1;
    }

    const auto start = std::chrono::steady_clock::now();
    for (std::uint64_t sequence = 1;; ++sequence) {
        const auto elapsed = std::chrono::steady_clock::now() - start;
        const auto time_ms = static_cast<std::uint64_t>(
            std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count());

        if (!send_all(client_socket, make_snapshot(sequence, time_ms))) {
            std::cout << "Visualization client disconnected.\n";
            break;
        }
        std::this_thread::sleep_for(kSamplePeriod);
    }

    closesocket(client_socket);
    closesocket(listen_socket);
    return 0;
}
