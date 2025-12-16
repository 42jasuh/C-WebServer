//
//  Server.h
//  hdelibc
//
//  Created by 서재환 on 12/17/25.
//

#ifndef Server_h
#define Server_h

#include <sys/socket.h>
#include <netinet/in.h>

struct Server
{
    int domain; // IPv4, IPv6 주소 체계
    int service; // STREAM(연결), DGRAM(비연결)
    int protocol; // TCP, UDP
    u_long interface; // 네트워크 인터페이스
    int port; // 서버 수신 포트
    int backlog; // 동시에 대기 할 연결 요청 최대 개수
    
    struct sockaddr_in address;
    
    int socket; // socket() 함수의 반환값
    
    void (*launch)(struct Server *server);
};

struct Server server_constructor(int domain, int service, int protocol, u_long interface, int port, int backlog, void (*launch)(struct Server *server));

#endif /* Server_h */
