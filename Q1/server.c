// receiver.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5415

typedef struct {
    int seq;
    int data;
} Frame;

int main() {
    int sockfd;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addr_len = sizeof(clientAddr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    memset(&serverAddr, 0, sizeof(serverAddr));

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

    int expectedSeq = 0;

    printf("Receiver started...\n");

    while (1) {

        Frame f;

        recvfrom(sockfd, &f, sizeof(f), 0,
                 (struct sockaddr*)&clientAddr, &addr_len);

        printf("Received Frame %d with data = %d\n",
               f.seq, f.data);

        // Simulate ACK loss
        int loseAck;
        printf("Lose ACK for frame %d? (1=yes,0=no): ", f.seq);
        scanf("%d", &loseAck);

        if (f.seq == expectedSeq) {

            if (!loseAck) {
                sendto(sockfd, &f.seq, sizeof(f.seq), 0,
                       (struct sockaddr*)&clientAddr, addr_len);

                printf("ACK %d sent\n", f.seq);
            }
            else {
                printf("ACK %d lost intentionally\n", f.seq);
            }

            expectedSeq++;
        }
        else {
            int ack = expectedSeq - 1;

            sendto(sockfd, &ack, sizeof(ack), 0,
                   (struct sockaddr*)&clientAddr, addr_len);

            printf("Duplicate ACK %d sent\n", ack);
        }
    }

    close(sockfd);

    return 0;
}