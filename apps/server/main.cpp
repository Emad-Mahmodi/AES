#include "aes/aes.hpp"
#include "aes/gcm.hpp"
#include "common/hex.hpp"
#include <iostream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#endif
int main(int argc, char **argv)
{
    int port = argc > 1 ? std::stoi(argv[1]) : 9000;
    std::cout << "AES server listening on " << port << "\n";
#ifdef _WIN32
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);
#endif
    int s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = INADDR_ANY;
    a.sin_port = htons(port);
    if (bind(s, (sockaddr *)&a, sizeof(a)) < 0 || listen(s, 8) < 0)
        return 1;
    while (true)
    {
        int c = accept(s, nullptr, nullptr);
        if (c < 0)
            continue;
        char buf[4096]{};
        int n = recv(c, buf, sizeof(buf) - 1, 0);
        if (n > 0)
        {
            std::string msg(buf, n);
            std::cout << "received: " << msg << "\n";
            std::string reply = "AES-SERVER-OK\n";
            send(c, reply.data(), (int)reply.size(), 0);
        }
#ifdef _WIN32
        closesocket(c);
#else
        close(c);
#endif
    }
}
