#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>

int main(){

    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);



    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr*)&addr, sizeof(addr));

    listen(serverSocket, 5);

    printf("Waiting for connections\n");

    int clientSocket = accept(serverSocket, NULL ,NULL);
    printf("Someone Connected\n");

    char message[] = "Hello Client";
    char buffer[1024];
    int bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    buffer[bytesRead] = '\0';
    printf("Client sent:\n%s\n", buffer);

    char response[] = "HTTP/1.1 200 OK\r\nContent-Length: 12\r\n\r\nHello Client";
    send(clientSocket, response, strlen(response), 0);
    close(clientSocket);
    close(serverSocket);





    return 0;
}
