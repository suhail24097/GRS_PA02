// Client Logic (High Level)
// Connect to server
// Start N threads
// Each thread:
// recv()
// loop for fixed time

/*
 * MT24097_Part_A1_Client.c
 * Two-Copy TCP Client Implementation using recv()
 * Roll No: MT24097
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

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

// ================= CLIENT THREAD DESIGN =================

// Arguments passed to each client thread
struct thread_args {
    char server_ip[32];
    int port;
    int duration;
    int msg_size;
};

// Global counters (shared across threads)
long long total_bytes_received = 0;
long long total_messages = 0;
pthread_mutex_t lock;

// ================= CLIENT THREAD FUNCTION =================

void *client_thread(void *arg) {

    struct thread_args *targs = (struct thread_args *)arg;

    int sock;
    struct sockaddr_in server_addr;
    struct timeval start, now;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    // Setup server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(targs->port);
    inet_pton(AF_INET, targs->server_ip, &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0) {
        perror("Connect failed");
        close(sock);
        pthread_exit(NULL);
    }

    // Allocate receive buffers
    struct message msg = create_message(targs->msg_size);

    // Record start time
    gettimeofday(&start, NULL);

    while (1) {

        // Check elapsed time
        gettimeofday(&now, NULL);
        double elapsed =
            (now.tv_sec - start.tv_sec) +
            (now.tv_usec - start.tv_usec) / 1000000.0;

        if (elapsed >= targs->duration)
            break;

        // recv() causes Kernel -> User copy (second copy)
        if (recv(sock, msg.f1, targs->msg_size, MSG_WAITALL) <= 0) break;
        if (recv(sock, msg.f2, targs->msg_size, MSG_WAITALL) <= 0) break;
        if (recv(sock, msg.f3, targs->msg_size, MSG_WAITALL) <= 0) break;
        if (recv(sock, msg.f4, targs->msg_size, MSG_WAITALL) <= 0) break;
        if (recv(sock, msg.f5, targs->msg_size, MSG_WAITALL) <= 0) break;
        if (recv(sock, msg.f6, targs->msg_size, MSG_WAITALL) <= 0) break;
        if (recv(sock, msg.f7, targs->msg_size, MSG_WAITALL) <= 0) break;
        if (recv(sock, msg.f8, targs->msg_size, MSG_WAITALL) <= 0) break;

        // Update global counters safely
        pthread_mutex_lock(&lock);
        total_bytes_received += 8LL * targs->msg_size;
        total_messages++;
        pthread_mutex_unlock(&lock);
    }

    // Cleanup
    free_message(&msg);
    close(sock);

    pthread_exit(NULL);
}

// ================= MAIN FUNCTION =================

int main(int argc, char *argv[]) {

    if (argc != 6) {
        printf("Usage: %s <server_ip> <port> <duration_sec> <msg_size> <threads>\n",
               argv[0]);
        return -1;
    }

    char server_ip[32];
    strcpy(server_ip, argv[1]);

    int port = atoi(argv[2]);
    int duration = atoi(argv[3]);
    int msg_size = atoi(argv[4]);
    int threads = atoi(argv[5]);

    pthread_t tid[threads];
    pthread_mutex_init(&lock, NULL);

    struct timeval start, end;
    gettimeofday(&start, NULL);

    // Create client threads
    for (int i = 0; i < threads; i++) {

        struct thread_args *targs =
            (struct thread_args *)malloc(sizeof(struct thread_args));

        strcpy(targs->server_ip, server_ip);
        targs->port = port;
        targs->duration = duration;
        targs->msg_size = msg_size;

        pthread_create(&tid[i], NULL, client_thread, targs);
    }

    // Wait for all threads
    for (int i = 0; i < threads; i++) {
        pthread_join(tid[i], NULL);
    }

    gettimeofday(&end, NULL);

    double total_time =
        (end.tv_sec - start.tv_sec) +
        (end.tv_usec - start.tv_usec) / 1000000.0;

    // Throughput calculation
    double throughput_gbps =
        (total_bytes_received * 8.0) /
        (total_time * 1e9);

    // Average latency per message (microseconds)
    double avg_latency_us =
        (total_time * 1e6) / total_messages;

    printf("\n==== A1 Two-Copy Client Results ====\n");
    printf("Total bytes received : %lld bytes\n", total_bytes_received);
    printf("Total messages       : %lld\n", total_messages);
    printf("Total time           : %.2f seconds\n", total_time);
    printf("Throughput           : %.3f Gbps\n", throughput_gbps);
    printf("Avg latency/message  : %.3f us\n", avg_latency_us);

    pthread_mutex_destroy(&lock);

    return 0;
}

//compile - gcc -pthread MT24097_Part_A1_Client.c -o client_A1
//run - ./client_A1 <server_ip> <port> <duration_sec> <msg_size> <thread_count>
//ex. - ./client_A1 127.0.0.1 9000 10 1024 4


//results - In the two-copy baseline, data is copied once from user space to kernel space during send() on the server side, 
// and once from kernel space to user space during recv() on the client side. This results in higher CPU utilization but serves as a reference point 
// for comparing one-copy and zero-copy optimizations.