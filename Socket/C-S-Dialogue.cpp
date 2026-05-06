#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <cstring>
using namespace std;

class SocketServer{
    public:
    SocketServer(){
        this->serverSocket = socket(
            AF_INET,
            SOCK_STREAM,
            0
        );
        this->server_addr.sin_family = AF_INET;
        this->server_addr.sin_port = htons(8080);
        this->server_addr.sin_addr.s_addr = INADDR_ANY;
        bind(this->serverSocket, (struct sockaddr*)&server_addr, sizeof(this->server_addr));
        listen(this->serverSocket, 3);
        addrlen = sizeof(this->server_addr);
    }
    void Listening(){
        cout << "------ Listening on port 8080 ------" << endl;
        char buffer[1024];
        while(true){
            new_socket = accept(
                serverSocket,
                (struct sockaddr*)&server_addr,
                (socklen_t*)&addrlen
            );
            buffer[1024] = {0};
            read(new_socket, buffer, 1024);
            cout << "Client: " << buffer << endl;
        }
    }
    private:
    socklen_t serverSocket;
    struct sockaddr_in server_addr;
    int addrlen;
    socklen_t new_socket;
};


int main(){
    SocketServer Server;
    return 0;
}