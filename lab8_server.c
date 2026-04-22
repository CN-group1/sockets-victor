#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Check if we are compiling on Windows or Linux/Mac
#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    // Tell the MSVC compiler to link the Winsock library (works in some IDEs)
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/socket.h>
#endif

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
#ifdef _WIN32
    // 1. Initialize Winsock (Required ONLY on Windows)
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        printf("Error initializing Winsock.\n");
        return 1;
    }
#endif

    // On Windows, sockets are of type SOCKET, on Linux they are int
#ifdef _WIN32
    SOCKET server_fd, client_socket;
    int client_addr_len;
#else
    int server_fd, client_socket;
    socklen_t client_addr_len;
#endif

    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE] = {0};

    // 2. Create the TCP socket (AF_INET = IPv4, SOCK_STREAM = TCP)
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Configure the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; 
    server_addr.sin_port = htons(PORT);

    // 3. Bind the socket to the specified port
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
    printf("Server successfully bound to port %d...\n", PORT);

    // 4. Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
#ifdef _WIN32
        closesocket(server_fd);
        WSACleanup();
#else
        close(server_fd);
#endif
        exit(EXIT_FAILURE);
    }
    printf("Server is listening and waiting for connections...\n");

    // 5. Accept client connection
    client_addr_len = sizeof(client_addr);
    client_socket = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_socket < 0) {
        perror("Accept failed");
#ifdef _WIN32
        closesocket(server_fd);
        WSACleanup();
#else
        close(server_fd);
#endif
        exit(EXIT_FAILURE);
    }

    // Display the connected client's IP address
    char *client_ip = inet_ntoa(client_addr.sin_addr);
    printf("A client connected from IP address: %s\n", client_ip);

    // Validate the connection with your partner
    if (strcmp(client_ip, "100.70.210.33") == 0) {
        printf("Connection validated: Partner successfully accessed the server!\n");
    }

    // 6. Two-way communication (Turn-based)
    while (1) {
        // --- 1. WAIT FOR CLIENT'S MESSAGE ---
        memset(buffer, 0, BUFFER_SIZE); 
        int valread = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
        
        if (valread > 0) {
            buffer[valread] = '\0'; 
            printf("\nFriend: %s\n", buffer);
        } else {
            printf("\nClient disconnected or error occurred.\n");
            break; 
        }

        // --- 2. SERVER'S TURN TO TYPE AND SEND ---
        printf("You (Server): ");
        memset(buffer, 0, BUFFER_SIZE);
        
        // Read input from the keyboard (stdin)
        if (fgets(buffer, BUFFER_SIZE, stdin) != NULL) {
            // Remove the newline character that fgets adds when you press Enter
            buffer[strcspn(buffer, "\n")] = 0;
            
            // Send the message to the client
            send(client_socket, buffer, strlen(buffer), 0);
            
            // If you type "exit", it breaks the loop and closes the connection
            if (strcmp(buffer, "exit") == 0) {
                printf("You ended the chat.\n");
                break;
            }
        }
    }

    // 7. Close connections
    printf("Closing connection...\n");
#ifdef _WIN32
    closesocket(client_socket);
    closesocket(server_fd);
    WSACleanup(); // Release Winsock resources
#else
    close(client_socket);
    close(server_fd);
#endif

    return 0;
}