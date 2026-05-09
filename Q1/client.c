// sender.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

#define PORT 5415
#define WINDOW_SIZE 3
#define TIMEOUT 20

typedef struct {
    int seq;
    int data;
} Frame;

int main() {
    int sockfd;
    struct sockaddr_in serverAddr;
    socklen_t addr_len = sizeof(serverAddr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int n;
    printf("Enter number of frames: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter frame values:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    int base = 0;
    int nextSeq = 0;
    int transmissions = 0;

    while (base < n) {

        // Send frames within window
        while (nextSeq < base + WINDOW_SIZE && nextSeq < n) {
            Frame f;
            f.seq = nextSeq;
            f.data = arr[nextSeq];

            sendto(sockfd, &f, sizeof(f), 0,
                   (struct sockaddr*)&serverAddr, addr_len);

            printf("Sent Frame %d\n", nextSeq);

            transmissions++;
            nextSeq++;
        }

        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(sockfd, &readfds);

        struct timeval tv;
        tv.tv_sec = TIMEOUT;
        tv.tv_usec = 0;

        int activity = select(sockfd + 1, &readfds, NULL, NULL, &tv);

        if (activity > 0) {
            int ack;

            recvfrom(sockfd, &ack, sizeof(ack), 0,
                     (struct sockaddr*)&serverAddr, &addr_len);

            printf("ACK received for %d\n", ack);

            base = ack + 1;
        }
        else {
            printf("Timeout! Retransmitting from %d\n", base);

            nextSeq = base;
        }
    }

    printf("All frames acknowledged.\n");
    printf("Total transmissions = %d\n", transmissions);

    close(sockfd);

    return 0;
}