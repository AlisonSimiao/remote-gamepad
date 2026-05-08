#include "websocket.hpp"
#include <iostream>

WebsocketServer::WebsocketServer(int port) : server(port, "0.0.0.0") {
    server.setOnClientMessageCallback([this](std::shared_ptr<ix::ConnectionState> connectionState, ix::WebSocket& webSocket, const ix::WebSocketMessagePtr& msg) {
        if (msg->type == ix::WebSocketMessageType::Open) {
            std::cout << "Client connected" << std::endl;
        } else if (msg->type == ix::WebSocketMessageType::Close) {
            std::cout << "Client disconnected" << std::endl;
        }
    });
}

WebsocketServer::~WebsocketServer() {
    stop();
}

void WebsocketServer::start() {
    auto res = server.listen();
    if (!res.first) {
        std::cerr << "Failed to start websocket server: " << res.second << std::endl;
        return;
    }
    server.start();
    std::cout << "Websocket server running on port " << server.getPort() << std::endl;
}

void WebsocketServer::stop() {
    server.stop();
}

void WebsocketServer::broadcast(const InputPacket& packet) {
    auto clients = server.getClients();
    for (auto client : clients) {
        client->sendBinary(std::string(reinterpret_cast<const char*>(&packet), sizeof(InputPacket)));
    }
}
