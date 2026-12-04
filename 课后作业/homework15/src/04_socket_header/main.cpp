// 使用跨平台 socket_compat.h：同一份主程序在 Windows / Linux 下都能编译。
#include "socket_compat.h"

#include <iostream>

int main() {
#if defined(_WIN32) || defined(WIN32)
    std::cout << "当前平台：Windows（使用 winsock2）\n";
#elif defined(__linux__)
    std::cout << "当前平台：Linux（使用 POSIX socket）\n";
#endif

    std::cout << "AF_INET = " << AF_INET
              << "，SOCK_STREAM = " << SOCK_STREAM << '\n';
    std::cout << "sizeof(socket_t) = " << sizeof(socket_t) << " 字节\n";
    std::cout << "invalid_socket = "
              << static_cast<long long>(invalid_socket) << '\n';

    socket_t s = invalid_socket;
    std::cout << "s == invalid_socket ? "
              << (s == invalid_socket ? "是" : "否") << '\n';
    std::cout << "close_socket 在本平台映射为 "
#if defined(_WIN32) || defined(WIN32)
              << "closesocket()\n";
#else
              << "close()\n";
#endif
    return 0;
}
