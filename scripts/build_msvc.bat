@echo off
setlocal

if not exist build mkdir build

cl /std:c++17 /EHsc /W4 /I. 01_tcp_echo\tcp_server.cpp ws2_32.lib /Fe:build\tcp_server.exe
cl /std:c++17 /EHsc /W4 /I. 01_tcp_echo\tcp_client.cpp ws2_32.lib /Fe:build\tcp_client.exe
cl /std:c++17 /EHsc /W4 /I. 02_udp_echo\udp_server.cpp ws2_32.lib /Fe:build\udp_server.exe
cl /std:c++17 /EHsc /W4 /I. 02_udp_echo\udp_client.cpp ws2_32.lib /Fe:build\udp_client.exe
cl /std:c++17 /EHsc /W4 /I. 03_tcp_frame_protocol\device_server.cpp ws2_32.lib /Fe:build\device_server.exe
cl /std:c++17 /EHsc /W4 /I. 03_tcp_frame_protocol\hmi_client.cpp ws2_32.lib /Fe:build\hmi_client.exe

echo Built programs in build\
