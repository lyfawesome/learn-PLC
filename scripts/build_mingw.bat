@echo off
setlocal

if not exist build mkdir build

set "CXX=g++"

echo Using compiler: %CXX%

"%CXX%" -std=c++17 -Wall -Wextra -I. 01_tcp_echo\tcp_server.cpp -lws2_32 -o build\tcp_server.exe
"%CXX%" -std=c++17 -Wall -Wextra -I. 01_tcp_echo\tcp_client.cpp -lws2_32 -o build\tcp_client.exe
"%CXX%" -std=c++17 -Wall -Wextra -I. 02_udp_echo\udp_server.cpp -lws2_32 -o build\udp_server.exe
"%CXX%" -std=c++17 -Wall -Wextra -I. 02_udp_echo\udp_client.cpp -lws2_32 -o build\udp_client.exe
"%CXX%" -std=c++17 -Wall -Wextra -I. 03_tcp_frame_protocol\device_server.cpp -lws2_32 -o build\device_server.exe
"%CXX%" -std=c++17 -Wall -Wextra -I. 03_tcp_frame_protocol\hmi_client.cpp -lws2_32 -o build\hmi_client.exe
"%CXX%" -std=c++17 -Wall -Wextra -I. 04_virtual_load_system\virtual_controller.cpp -lws2_32 -o build\virtual_controller.exe
"%CXX%" -std=c++17 -Wall -Wextra -I. 04_virtual_load_system\virtual_visualization_client.cpp -lws2_32 -o build\virtual_visualization_client.exe

echo Built programs in build\
