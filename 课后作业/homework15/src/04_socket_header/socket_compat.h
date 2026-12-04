// 跨平台 Socket 兼容头：用条件编译隔离 Windows 与 Linux 的 API 差异。
// 只做类型/常量/关闭函数映射，真正创建 socket 时还需链接 ws2_32（Windows）。
#ifndef SOCKET_COMPAT_H_
#define SOCKET_COMPAT_H_

#if defined(_WIN32) || defined(WIN32)

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>

using socket_t = SOCKET;
const socket_t invalid_socket = INVALID_SOCKET;

inline int close_socket(socket_t s) {
    return closesocket(s);
}
inline int socket_error() {
    return WSAGetLastError();
}

#elif defined(__linux__) || defined(__unix__)

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cerrno>

using socket_t = int;
const socket_t invalid_socket = -1;

inline int close_socket(socket_t s) {
    return ::close(s);
}
inline int socket_error() {
    return errno;
}

#else
#error "socket_compat.h: 尚未支持的平台，请补充条件编译分支"
#endif

#endif // SOCKET_COMPAT_H_
