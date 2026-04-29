#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include "shared.h"

int main() {
    int shmid = shmget(1234, sizeof(shared_data), 0666 | IPC_CREAT);
    shared_data *data = (shared_data*) shmat(shmid, NULL, 0);

    data->in = 0;
    data->out = 0;

    sem_init(&data->empty, 1, BUFFER_SIZE);
    sem_init(&data->full, 1, 0);
    sem_init(&data->mutex, 1, 1);

    for(int i = 1; i <= 10; i++) {
        sem_wait(&data->empty);
        sem_wait(&data->mutex);

        data->buffer[data->in] = i;
        printf("Produced: %d\n", i);
        data->in = (data->in + 1) % BUFFER_SIZE;

        sem_post(&data->mutex);
        sem_post(&data->full);

        sleep(1);
    }

    return 0;
}

