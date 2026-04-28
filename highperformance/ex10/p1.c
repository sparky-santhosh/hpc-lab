#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

typedef struct Node {
    char *line;
    struct Node *next;
} Node;

typedef struct {
    Node *front, *rear;
} Queue;

void enqueue(Queue *q, const char *line) {
    Node *new_node = malloc(sizeof(Node));
    new_node->line = strdup(line);
    new_node->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = new_node;
        return;
    }
    q->rear->next = new_node;
    q->rear = new_node;
}

char* dequeue(Queue *q) {
    if (q->front == NULL) return NULL;
    Node *temp = q->front;
    char *line = temp->line;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    free(temp);
    return line;
}

int main() {
    Queue shared_queue = {NULL, NULL};
    char *files[] = {"file1.txt", "file2.txt"};
    int num_files = 2;
    int producer_finished = 0;
    int i;
    printf("-----------TOKENIZING LINES FROM THE FILES WITH COMMON SHARED QUEUE BY PRODUCER-CONSUMER PROBLEM USING OPENMP------------\n\n\n");
    #pragma omp parallel sections
    {

        #pragma omp section
        {
            for (i = 0; i < num_files; i++) {
                FILE *fp = fopen(files[i], "r");
                if (!fp) {
                    printf("[Producer] Error: Could not open %s\n", files[i]);
                    continue;
                }
                char buffer[1024];
                while (fgets(buffer, sizeof(buffer), fp)) {
                    #pragma omp critical(queue_lock)
                    {
                        enqueue(&shared_queue, buffer);

                        printf("[Producer] Read and Queued: %s", buffer);
                    }
                }
                fclose(fp);
            }
            #pragma omp atomic write
            producer_finished = 1;
        }


        #pragma omp section
        {
            while (1) {
                char *line = NULL;
                int finished;

                #pragma omp critical(queue_lock)
                {
                    line = dequeue(&shared_queue);
                }

                if (line) {
                    char *token = strtok(line, " \t\n\r");
                    while (token) {
                        #pragma omp critical(stdout_lock)
                        {

                            printf("[Consumer] Token: %s \n",token);
                        }
                        token = strtok(NULL, " \t\n\r");
                    }
                    free(line);
                } else {
                    #pragma omp atomic read
                    finished = producer_finished;
                    if (finished) break;
                }
            }
        }
    }
    return 0;
}
