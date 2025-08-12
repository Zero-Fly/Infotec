#include <iostream>
#include <string>
#include <cstring>
#include <pthread.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <getopt.h>

struct ThreadArgs {
    std::string ip;
    std::string nick;
    int port;
};

void* listener_thread(void* arg) {
    const auto args = static_cast<ThreadArgs*>(arg);
    const int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        return nullptr;
    }

    constexpr int yes = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(args->port);
    inet_pton(AF_INET, args->ip.c_str(), &addr.sin_addr);

    if (bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        perror("bind");
        close(sock);
        return nullptr;
    }

    while (true) {
        char buf[2048];
        sockaddr_in sender_addr{};
        socklen_t len = sizeof(sender_addr);
        ssize_t n = recvfrom(sock, buf, sizeof(buf) - 1, 0, reinterpret_cast<sockaddr*>(&sender_addr), &len);
        if (n > 0) {
            buf[n] = '\0';
            char sender_ip[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &sender_addr.sin_addr, sender_ip, sizeof(sender_ip));

            char* nick_end = static_cast<char*>(memchr(buf, '\0', n));
            if (nick_end) {
                std::string recv_nick(buf, nick_end - buf);
                std::string msg(nick_end + 1, n - (nick_end - buf + 1));
                std::cout << sender_ip << " " << recv_nick << ": " << msg << std::endl;
            }
        }
    }

    close(sock);
    return nullptr;
}

void* sender_thread(void* arg) {
    const auto args = static_cast<ThreadArgs*>(arg);
    const int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        return nullptr;
    }

    constexpr int yes = 1;
    setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &yes, sizeof(yes));

    sockaddr_in addr{};
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(args->port);
    inet_pton(AF_INET, "255.255.255.255", &addr.sin_addr);

    while (true) {
        std::string message;
        std::getline(std::cin, message);
        if (message.size() > 1000) {
            message = message.substr(0, 1000);
        }
        std::string payload = args->nick + '\0' + message;
        sendto(sock, payload.c_str(), payload.size(), 0, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    }

    close(sock);
    return nullptr;
}

int main(const int argc, char** argv) {
    std::string listen_ip;
    int port = -1;
    int opt;
    while ((opt = getopt(argc, argv, "i:p:")) != -1) {
        switch (opt) {
            case 'i':
                listen_ip = optarg;
                break;
            case 'p':
                port = std::stoi(optarg);
                break;
            default:
                std::cerr << "Usage: " << argv[0] << " -i <IPv4 address> -p <port>" << std::endl;
                return 1;
        }
    }

    if (listen_ip.empty() || port == -1) {
        std::cerr << "Usage: " << argv[0] << " -i <IPv4 address> -p <port>" << std::endl;
        return 1;
    }

    std::cout << "Enter your nickname: ";
    std::string nickname;
    std::cin >> nickname;
    std::cin.ignore();  // Ignore newline after nickname input

    ThreadArgs args = {listen_ip, nickname, port};

    pthread_t listener, sender;
    pthread_create(&listener, nullptr, listener_thread, &args);
    pthread_create(&sender, nullptr, sender_thread, &args);

    pthread_join(listener, nullptr);
    pthread_join(sender, nullptr);

    return 0;
}