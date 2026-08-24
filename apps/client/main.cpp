#include <iostream>
#include <string>
#include <cstring>
#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif
int main(int argc, char **argv)
{
    std::string host = argc > 1 ? argv[1] : "127.0.0.1";
    int port = argc > 2 ? std::stoi(argv[2]) : 9000;
#ifdef _WIN32
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);
#endif
    int s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(port);
    inet_pton(AF_INET, host.c_str(), &a.sin_addr);
    if (connect(s, (sockaddr *)&a, sizeof(a)) < 0)
    {
        std::cerr << "connect failed\n";
        return 1;
    }
    std::string msg = "AES-CLIENT-HELLO\n";
    send(s, msg.data(), (int)msg.size(), 0);
    char b[1024]{};
    int n = recv(s, b, sizeof(b) - 1, 0);
    if (n > 0)
        std::cout.write(b, n);
#ifdef _WIN32
    closesocket(s);
#else
    close(s);
#endif
}
