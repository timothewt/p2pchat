#include "peer.hpp"

#include <boost/asio/read_until.hpp>
#include <boost/asio/streambuf.hpp>
#include <boost/asio/write.hpp>
#include <boost/system/detail/error_code.hpp>
#include <iostream>
#include <istream>
#include <memory>
#include <string>
#include <thread>

Peer::Peer(const std::string& name, unsigned short port)
    : name(name), acceptor(io_context, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port))
{
}

void Peer::start()
{
    start_accept();
    std::thread([this]() { io_context.run(); }).detach();
}

void Peer::send_message(const std::string& message)
{
    std::string formatted_message = "[" + name + "] " + message + "\n";

    std::lock_guard<std::mutex> lock(peers_mutex);
    for (auto& peer : connected_peers)
    {
        if (!peer.active)
            continue;

        try
        {
            boost::asio::write(peer.socket, boost::asio::buffer(formatted_message));
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error sending message to " << peer.ip << ":" << peer.port << ": " << e.what() << std::endl;
            peer.active = false;
        }
    }
}

void Peer::connect(const std::string& ip, unsigned short port)
{
    boost::asio::ip::tcp::socket socket(io_context);
    socket.connect(boost::asio::ip::tcp::endpoint(boost::asio::ip::make_address(ip), port));

    std::size_t peer_index;
    {
        std::lock_guard<std::mutex> lock(peers_mutex);
        connected_peers.emplace_back(std::move(socket), ip, port);
        peer_index = connected_peers.size() - 1;
    }

    start_read(peer_index);
}

void Peer::start_accept()
{
    auto socket = std::make_shared<boost::asio::ip::tcp::socket>(io_context);
    acceptor.async_accept(*socket,
                          [this, socket](boost::system::error_code ec)
                          {
                              if (not ec)
                              {
                                  std::string    ip   = socket->remote_endpoint().address().to_string();
                                  unsigned short port = socket->remote_endpoint().port();

                                  std::cout << "[INFO] Accepted connection from " << ip << ":" << port << std::endl;

                                  std::size_t peer_index;
                                  {
                                      std::lock_guard<std::mutex> lock(peers_mutex);
                                      connected_peers.emplace_back(std::move(*socket), ip, port);
                                      peer_index = connected_peers.size() - 1;
                                  }

                                  start_read(peer_index);
                              }
                              else
                              {
                                  std::cerr << "[INFO] Accept error: " << ec.message() << std::endl;
                              }

                              start_accept();
                          });
}

void Peer::start_read(std::size_t peer_index)
{
    auto buffer = std::make_shared<boost::asio::streambuf>();

    {
        std::lock_guard<std::mutex> lock(peers_mutex);
        if (peer_index >= connected_peers.size() or not connected_peers[peer_index].active)
            return;

        boost::asio::async_read_until(
            connected_peers[peer_index].socket, *buffer, '\n',
            [this, peer_index, buffer](boost::system::error_code ec, std::size_t bytes_transferred)
            {
                if (not ec)
                {
                    std::istream is(buffer.get());
                    std::string  message;
                    std::getline(is, message);

                    std::cout << message << std::endl;

                    start_read(peer_index);
                }
                else
                {
                    std::lock_guard<std::mutex> lock(peers_mutex);
                    if (peer_index < connected_peers.size())
                    {
                        if (ec == boost::asio::error::eof)
                        {
                            std::cout << "[INFO] Peer " << connected_peers[peer_index].ip << ":"
                                      << connected_peers[peer_index].port << " disconnected" << std::endl;
                        }
                        else
                        {
                            std::cerr << "Error on receive from " << connected_peers[peer_index].ip << ":"
                                      << connected_peers[peer_index].port << ": " << ec.message() << std::endl;
                        }
                        connected_peers[peer_index].active = false;
                    }
                }
            });
    }
}
