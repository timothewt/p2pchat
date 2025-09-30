#pragma once

#include <boost/asio.hpp>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

struct PeerInfo
{
    boost::asio::ip::tcp::socket socket;
    std::string                  ip;
    unsigned short               port;
    bool                         active;

    PeerInfo(boost::asio::ip::tcp::socket&& sock, const std::string& ip, unsigned short port)
        : socket(std::move(sock)), ip(ip), port(port), active(true)
    {
    }
};

class Peer
{
   public:
    explicit Peer(const std::string& name, unsigned short port);

    void start();
    void connect(const std::string& ip, unsigned short port);
    void send_message(const std::string& message);

   private:
    void start_accept();
    void start_read(std::size_t peer_index);

    std::string                    name;
    boost::asio::io_context        io_context;
    std::vector<PeerInfo>          connected_peers;
    std::mutex                     peers_mutex;
    boost::asio::ip::tcp::acceptor acceptor;
};
