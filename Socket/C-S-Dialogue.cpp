#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <cstring>
#include <string>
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
        cout << "------ Listening on port 8080 ------" << endl;
    }
    void Listening(){
        new_socket = accept(
            serverSocket,
            (struct sockaddr*)&server_addr,
            (socklen_t*)&addrlen
        );
        buffer[1024] = {0};
        read(new_socket, buffer, 1024);
        cout << "Client: " << buffer << endl; 
        if(buffer == "over"){
            exit(0);
        }
    }
    void answerClient(){
        getline(cin, this->msg);
        const string tempString = msg;
        const char* hello = msg.c_str();
        send(new_socket, hello, strlen(hello), 0);
    }
    ~SocketServer(){
        close(new_socket);
        close(serverSocket);
    }
    private:
    socklen_t serverSocket;
    struct sockaddr_in server_addr;
    int addrlen;
    socklen_t new_socket;
    string msg;
    char buffer[1024];
};

class SocketClient{
    public:
    SocketClient(){
        ServerSocket = socket(
            AF_INET,
            SOCK_STREAM,
            0
        );
        this->server_addr.sin_family= AF_INET;
        this->server_addr.sin_port = htons(8080);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
        connect(ServerSocket, (struct sockaddr*)&server_addr, sizeof(server_addr));
    }

    void sendServer(){
        getline(cin, msg);
        const char* hello = msg.c_str();
        send(ServerSocket, hello, strlen(hello), 0);
    }

    void receiveServer(){
        read(ServerSocket, this->buffer, 1024);
        cout << "Server: " << buffer << endl;
    }

    ~SocketClient(){
        close(ServerSocket);
    }
    private:
    socklen_t ServerSocket;
    struct sockaddr_in server_addr;
    char buffer[1024];
    string msg;
};
void dialogue(){
    SocketServer Server;
    SocketClient Client;
    int cnt = 0;
    Client.sendServer();
    while(cnt < 3){
        Server.Listening();
        Server.answerClient();
        Client.receiveServer();
    }
}
int main(){
    dialogue();
    return 0;
}