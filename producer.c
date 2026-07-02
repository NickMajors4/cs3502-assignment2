#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <semaphore.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#include "buffer.h"

int main(int argc, char *argv[])
{
 
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <id> <num_items>\n", argv[0]);
        return 1;
    }

    int producer_id = atoi(argv[1]);
    int num_items = atoi(argv[2]);
    int shm_id = shmget(
        SHM_KEY,
        sizeof(shared_buffer_t),
        IPC_CREAT | 0666
    );

    shared_buffer_t *buffer =
        (shared_buffer_t *)shmat(shm_id, NULL, 0);

    if (buffer == (void *)-1)
    {
        perror("shmat");
        return 1;
    }
    sem_t *empty = sem_open("/sem_empty", O_CREAT, 0644, BUFFER_SIZE);
    sem_t *full = sem_open("/sem_full", O_CREAT, 0644, 0);
    sem_t *mutex = sem_open("/sem_mutex", O_CREAT, 0644, 1);
    for (int i = 0; i < num_items; i++)
    {
         int value = producer_id * 1000 + i;

    sem_wait(empty);
    sem_wait(mutex);

    buffer->buffer[buffer->head].value = value;
    buffer->buffer[buffer->head].producer_id = producer_id;

    buffer->head = (buffer->head + 1) % BUFFER_SIZE;
    buffer->count++;

    sem_post(mutex);
    sem_post(full);

    printf("Producer %d: Produced value %d\n", producer_id, value);
   }
    return 0;
}

