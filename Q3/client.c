/*
 * client.c - TCP Client for Remote Integer Division
 * Compile: gcc -o client client.c
 * Run:     ./client
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_IP   "127.0.0.1"
#define PORT        54315
#define BUFFER_SIZE 256

int main() {
    int sock_fd;
    struct sockaddr_in server_addr;
    char send_buf[BUFFER_SIZE];
    char recv_buf[BUFFER_SIZE];

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Connect to server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family      = AF_INET;
    server_addr.sin_port        = htons(PORT);

    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    printf("Connected to server at %s:%d\n\n", SERVER_IP, PORT);
    printf("Enter two integers (dividend divisor).\n");
    printf("To quit, enter m n where m != 0 and m < n (e.g., 3 7).\n\n");

    // /Interactive loop
    while (1) {
        int dividend, divisor;

        printf("Enter dividend and divisor: ");
        fflush(stdout);

        if (scanf("%d %d", &dividend, &divisor) != 2) {
            printf("Invalid input. Please enter two integers.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        //Send formatted string to server
        snprintf(send_buf, sizeof(send_buf), "%d %d\n", dividend, divisor);
        if (send(sock_fd, send_buf, strlen(send_buf), 0) < 0) {
            perror("send");
            break;
        }

        /* ── Receive reply ── */
        memset(recv_buf, 0, BUFFER_SIZE);
        ssize_t bytes = recv(sock_fd, recv_buf, BUFFER_SIZE - 1, 0);
        if (bytes <= 0) {
            printf("Server closed the connection.\n");
            break;
        }

        printf("Server reply: %s", recv_buf);

        // TERMINATION
        if (strncmp(recv_buf, "BYE", 3) == 0) {
            printf("Termination acknowledged. Closing connection.\n");
            break;
        }
    }

    close(sock_fd);
    printf("Client exiting.\n");
    return 0;
}
