#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include "shared.h"

int main() {
    int shmid = shmget(1234, sizeof(shared_data), 0666);
    shared_data *data = (shared_data*) shmat(shmid, NULL, 0);

    for(int i = 1; i <= 10; i++) {
        sem_wait(&data->full);
        sem_wait(&data->mutex);

        int item = data->buffer[data->out];
        printf("Consumed: %d\n", item);
        data->out = (data->out + 1) % BUFFER_SIZE;

        sem_post(&data->mutex);
        sem_post(&data->empty);

        sleep(2);
    }

    return 0;
}
