#include <iostream>
#include <sstream>
#include <string>
#include "peer.hpp"

int main()
{
    std::string    name;
    unsigned short port;

    std::cout << "Enter your name: ";
    std::getline(std::cin, name);

    std::cout << "Enter your port: ";
    std::cin >> port;
    std::cin.ignore();

    Peer peer(name, port);
    peer.start();

    std::cout << "P2P Chat started on port " << port << ".\n";
    std::cout << "Commands:\n";
    std::cout << "  /connect <ip> <port> - Connect to a peer\n";
    std::cout << "  /quit - Exit the program\n";
    std::cout << "Type messages to send:\n";

    std::string input;
    while (std::getline(std::cin, input))
    {
        if (input.empty())
            continue;

        if (input == "/quit")
        {
            break;
        }
        else if (input.starts_with("/connect "))
        {
            std::istringstream iss(input.substr(9));
            std::string        ip;
            unsigned short     peer_port;

            if (iss >> ip >> peer_port)
            {
                try
                {
                    peer.connect(ip, peer_port);
                    std::cout << "Connected to " << ip << ":" << peer_port << "\n";
                }
                catch (const std::exception& e)
                {
                    std::cout << "Connection failed: " << e.what() << "\n";
                }
            }
            else
            {
                std::cout << "Usage: /connect <ip> <port>\n";
            }
        }
        else
        {
            peer.send_message(input);
        }
    }

    return 0;
}
