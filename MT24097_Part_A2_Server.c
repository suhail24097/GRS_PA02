/*
 * MT24097_Part_A2_Server.c
 * One-Copy TCP Server using sendmsg()
 * Roll No: MT24097
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/uio.h>   // iovec, sendmsg

// ================= COMMON DESIGN =================

// Message structure with 8 heap-allocated fields
struct message {
    char *f1;
    char *f2;
    char *f3;
    char *f4;
    char *f5;
    char *f6;
    char *f7;
    char *f8;
};

// Allocate message buffers
struct message create_message(int size) {

    struct message msg;

    msg.f1 = malloc(size);
    msg.f2 = malloc(size);
    msg.f3 = malloc(size);
    msg.f4 = malloc(size);
    msg.f5 = malloc(size);
    msg.f6 = malloc(size);
    msg.f7 = malloc(size);
    msg.f8 = malloc(size);

    memset(msg.f1, 'A', size);
    memset(msg.f2, 'B', size);
    memset(msg.f3, 'C', size);
    memset(msg.f4, 'D', size);
    memset(msg.f5, 'E', size);
    memset(msg.f6, 'F', size);
    memset(msg.f7, 'G', size);
    memset(msg.f8, 'H', size);

    return msg;
}

// Free message buffers
void free_message(struct message *msg) {

    free(msg->f1);
    free(msg->f2);
    free(msg->f3);
    free(msg->f4);
    free(msg->f5);
    free(msg->f6);
    free(msg->f7);
    free(msg->f8);
}

// Thread arguments
struct thread_args {
    int client_fd;
    int msg_size;
};

// ================= THREAD FUNCTION =================

void *client_handler(void *arg) {

    struct thread_args *targs = (struct thread_args *)arg;
    int sock = targs->client_fd;
    int size = targs->msg_size;

    struct message msg = create_message(size);

    // Prepare iovec array (scatter-gather)
    struct iovec iov[8];
    iov[0].iov_base = msg.f1; iov[0].iov_len = size;
    iov[1].iov_base = msg.f2; iov[1].iov_len = size;
    iov[2].iov_base = msg.f3; iov[2].iov_len = size;
    iov[3].iov_base = msg.f4; iov[3].iov_len = size;
    iov[4].iov_base = msg.f5; iov[4].iov_len = size;
    iov[5].iov_base = msg.f6; iov[5].iov_len = size;
    iov[6].iov_base = msg.f7; iov[6].iov_len = size;
    iov[7].iov_base = msg.f8; iov[7].iov_len = size;

    struct msghdr msg_hdr;
    memset(&msg_hdr, 0, sizeof(msg_hdr));
    msg_hdr.msg_iov = iov;
    msg_hdr.msg_iovlen = 8;

    while (1) {

        /*
         * sendmsg():
         * - Single system call
         * - Kernel reads directly from user buffers
         * - Eliminates extra user-space copy
         */
        if (sendmsg(sock, &msg_hdr, 0) <= 0)
            break;
    }

    free_message(&msg);
    close(sock);
    free(targs);
    return NULL;
}

// ================= MAIN =================

int main(int argc, char *argv[]) {

    if (argc != 4) {
        printf("Usage: %s <port> <msg_size> <threads>\n", argv[0]);
        return -1;
    }

    int port = atoi(argv[1]);
    int msg_size = atoi(argv[2]);
    int threads = atoi(argv[3]);

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket failed");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    bind(server_fd, (struct sockaddr *)&server_addr,
         sizeof(server_addr));

    listen(server_fd, threads);

    printf("A2 One-Copy Server listening on port %d\n", port);

    while (1) {

        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd < 0) continue;

        struct thread_args *targs =
            malloc(sizeof(struct thread_args));

        targs->client_fd = client_fd;
        targs->msg_size = msg_size;

        pthread_t tid;
        pthread_create(&tid, NULL, client_handler, targs);
        pthread_detach(tid);
    }

    close(server_fd);
    return 0;
}

//compile - gcc -pthread MT24097_Part_A2_Server.c -o server_A2
//run - ./server_A2 <port> <msg_size> <thread_count>
//ex. - ./server_A2 9001 1024 4
