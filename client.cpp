#include <iostream>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")
using namespace std;

int main() {
    WSADATA wsa;
    SOCKET clientSocket;
    sockaddr_in serverAddr{};
    char buffer[1024];

    WSAStartup(MAKEWORD(2,2), &wsa);

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    cout << "Connected to server!\n";

    while (true) {
        cout << "You: ";
        cin.getline(buffer, 1024);
        send(clientSocket, buffer, strlen(buffer), 0);

        int bytes = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytes <= 0) break;
        buffer[bytes] = '\0';
        cout << "Server: " << buffer << endl;
    }

    closesocket(clientSocket);
    WSACleanup();
    return 0;
}