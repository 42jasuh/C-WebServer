//
//  Server.c
//  hdelibc
//
//  Created by 서재환 on 12/17/25.
//

#include "Server.h"
#include <stdio.h>
#include <stdlib.h>

struct Server server_constructor(int domain, int service, int protocol, u_long interface, int port, int backlog, void (*launch)(struct Server *server))
{
    struct Server server;
    
    server.domain = domain;
    server.service = service;
    server.protocol = protocol;
    server.interface = interface;
    server.port = port;
    server.backlog = backlog;
    
    server.address.sin_family = domain;
    server.address.sin_port = htons(port);
    server.address.sin_addr.s_addr = htonl(interface);
    
    // IP와 PORT에 연결되지 않은 빈 통로 상태, 네트워크 계층(커널 공간)에 통신 할 통로를 마련하는 의미
    server.socket = socket(domain, service, protocol);
    
    // 대표적인 시스템콜 socket, bind, listen, accept, read, write
    if (server.socket == -1)
    {
        perror("Failed to connec socket...\n");
        exit(1);
    }
    
    // 소켓을 특정 IP와 PORT로 연결하는 작업
    if (bind(server.socket, (struct sockaddr *)&server.address, sizeof(server.address)) < 0)
    {
        perror("Failed to bind socket...\n");
        exit(1);
    }
    
    if (listen(server.socket, server.backlog) < 0)
    {
        perror("Failed to start listening...\n");
        exit(1);
    }
    
    server.launch = launch;
    
    return server;
}
