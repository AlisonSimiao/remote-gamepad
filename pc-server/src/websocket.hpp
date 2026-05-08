#pragma once
#include <ixwebsocket/IXWebSocketServer.h>
#include "protocol.hpp"

class WebsocketServer {
public:
    WebsocketServer(int port = 8080);
    ~WebsocketServer();

    void start();
    void stop();
    void broadcast(const InputPacket& packet);

private:
    ix::WebSocketServer server;
};
