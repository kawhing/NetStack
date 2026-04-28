#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
using namespace std;

int main(){
    int serverSocket = socket(
        AF_INET,
        SOCK_STREAM,
        0
    );
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr*)&server_addr, sizeof(server_addr));

    listen(serverSocket, 3);
    cout << "Server正在监听8080----" << endl;
    
    int addrlen = sizeof(server_addr);
    int new_socket = accept(
        serverSocket,
        (struct sockaddr*)&server_addr,
        (socklen_t*)&addrlen
    );
    char buffer[1024] = {0};
    read(new_socket, buffer, 1024);
    cout << "Client: " << buffer << endl;

    const char* hello = "Hello World! I'm Server";
    send(new_socket, hello, strlen(hello), 0);

    close(new_socket);
    close(serverSocket);
    return 0;
}