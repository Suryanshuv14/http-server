#include <stdio.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

int main(){

	int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
	
	struct sockaddr_in socketAddresses;
	socketAddresses.sin_family = AF_INET;
	socketAddresses.sin_port = htons(8080);
	socketAddresses.sin_addr.s_addr = INADDR_ANY;

	bind(serverSocket, (struct sockaddr*)&socketAddresses, sizeof(socketAddresses));
	
	listen(serverSocket, 5);

	printf("Waiting for connections\n");

	int clientSocket = accept(serverSocket, NULL, NULL);
	printf("Someone Connectd\n");
	
	char message[] ="Hello Client";

	send(clientSocket, message,sizeof(message), 0);
	
	close(serverSocket);
	close(clientSocket);


return 0;
}

