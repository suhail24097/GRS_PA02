// Server Logic (High Level)
// Socket create
// Bind + listen
// Accept client
// Spawn thread
// Thread loop:
// Create message
// send()
// repeat
/*
 * MT24097_Part_A1_Server.c
 * Two-Copy TCP Server Implementation using send()
 * Roll No: MT24097
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>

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

// Allocate message fields on heap
struct message create_message(int field_size) {

    struct message msg;

    msg.f1 = (char *)malloc(field_size);
    msg.f2 = (char *)malloc(field_size);
    msg.f3 = (char *)malloc(field_size);
    msg.f4 = (char *)malloc(field_size);
    msg.f5 = (char *)malloc(field_size);
    msg.f6 = (char *)malloc(field_size);
    msg.f7 = (char *)malloc(field_size);
    msg.f8 = (char *)malloc(field_size);

    // Initialize with dummy data
    memset(msg.f1, 'A', field_size);
    memset(msg.f2, 'B', field_size);
    memset(msg.f3, 'C', field_size);
    memset(msg.f4, 'D', field_size);
    memset(msg.f5, 'E', field_size);
    memset(msg.f6, 'F', field_size);
    memset(msg.f7, 'G', field_size);
    memset(msg.f8, 'H', field_size);

    return msg;
}

// Free message memory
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

// Arguments passed to each server thread
struct thread_args {
    int client_fd;
    int msg_size;
};

// ================= SERVER THREAD FUNCTION =================

void *client_handler(void *arg) {

    struct thread_args *targs = (struct thread_args *)arg;
    int client_fd = targs->client_fd;
    int msg_size = targs->msg_size;

    // Create message once per thread
    struct message msg = create_message(msg_size);

    while (1) {

        // Two-copy baseline: send() causes
        // User -> Kernel copy
        if (send(client_fd, msg.f1, msg_size, 0) <= 0) break;
        if (send(client_fd, msg.f2, msg_size, 0) <= 0) break;
        if (send(client_fd, msg.f3, msg_size, 0) <= 0) break;
        if (send(client_fd, msg.f4, msg_size, 0) <= 0) break;
        if (send(client_fd, msg.f5, msg_size, 0) <= 0) break;
        if (send(client_fd, msg.f6, msg_size, 0) <= 0) break;
        if (send(client_fd, msg.f7, msg_size, 0) <= 0) break;
        if (send(client_fd, msg.f8, msg_size, 0) <= 0) break;
    }

    // Cleanup
    free_message(&msg);
    close(client_fd);
    free(targs);

    return NULL;
}

// ================= MAIN FUNCTION =================

int main(int argc, char *argv[]) {

    if (argc != 4) {
        printf("Usage: %s <port> <msg_size> <thread_count>\n", argv[0]);
        return -1;
    }

    int port = atoi(argv[1]);
    int msg_size = atoi(argv[2]);
    int max_threads = atoi(argv[3]);

    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    // Bind socket
    if (bind(server_fd, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(server_fd, max_threads) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("A1 Two-Copy Server listening on port %d\n", port);

    // Accept clients continuously
    while (1) {

        client_fd = accept(server_fd,
                           (struct sockaddr *)&client_addr,
                           &client_len);

        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }

        // Allocate thread arguments
        struct thread_args *targs =
            (struct thread_args *)malloc(sizeof(struct thread_args));

        targs->client_fd = client_fd;
        targs->msg_size = msg_size;

        pthread_t tid;
        pthread_create(&tid, NULL, client_handler, targs);
        pthread_detach(tid);
    }

    close(server_fd);
    return 0;
}

//compile command -> gcc -pthread MT24097_Part_A1_Server.c -o server_A1
//run command -> ./server_A1 <port> <msg_size> <thread_count>
// example command -> ./server_A1 9000 1024 4
