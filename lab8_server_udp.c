#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/socket.h>
#endif

#define PORT 8081
#define BUFFER_SIZE 1024

int main() {
#ifdef _WIN32
    // Initialize Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        printf("Error initializing Winsock.\n");
        return 1;
    }
    SOCKET server_fd;
    int client_addr_len;
#else
    int server_fd;
    socklen_t client_addr_len;
#endif

    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // 1. Create UDP socket (Note: SOCK_DGRAM instead of SOCK_STREAM)
    if ((server_fd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Configure the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; 
    server_addr.sin_port = htons(PORT);

    // 2. Bind the socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
#ifdef _WIN32
        closesocket(server_fd);
        WSACleanup();
#else
        close(server_fd);
#endif
        exit(EXIT_FAILURE);
    }

    printf("UDP Server successfully bound to port %d...\n", PORT);
    printf("Waiting for the rapid stream of messages from the client...\n\n");

    client_addr_len = sizeof(client_addr);
    int total_messages = 0;

    // 3. Receive messages with recvfrom (Continuous loop)
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        
        // In UDP we use recvfrom to also know WHO sent the packet
        int valread = recvfrom(server_fd, buffer, BUFFER_SIZE - 1, 0, 
                              (struct sockaddr *)&client_addr, &client_addr_len);
        
        if (valread > 0) {
            buffer[valread] = '\0';
            
            // Get the client's IP address
            char *client_ip = inet_ntoa(client_addr.sin_addr);
            
            total_messages++;
            printf("Message #%d [%s]: %s\n", total_messages, client_ip, buffer);

            // If your friend sends a message with the text "STOP", we stop the server
            if (strcmp(buffer, "STOP") == 0) {
                printf("\nReceived the stop signal! Total packets captured: %d\n", total_messages);
                break;
            }
        }
    }

    // 4. Close the UDP socket
    printf("Closing UDP socket...\n");
#ifdef _WIN32
    closesocket(server_fd);
    WSACleanup();
#else
    close(server_fd);
#endif

    return 0;
}