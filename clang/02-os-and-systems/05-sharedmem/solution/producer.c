#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>

#define SHM_NAME "/my_shared_mem"
#define SHM_SIZE 4096

typedef struct {
    volatile int ready;
    char message[256];
} SharedData;

int main(void) {
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0644);
    if (fd == -1) {
        perror("shm_open");
        return 1;
    }

    if (ftruncate(fd, SHM_SIZE) == -1) {
        perror("ftruncate");
        shm_unlink(SHM_NAME);
        return 1;
    }

    SharedData *data = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE,
                            MAP_SHARED, fd, 0);
    if (data == MAP_FAILED) {
        perror("mmap");
        shm_unlink(SHM_NAME);
        return 1;
    }
    close(fd);

    data->ready = 0;
    const char *msg = "Hello from producer! PID: ";
    snprintf(data->message, sizeof(data->message), "%s%d", msg, getpid());

    __sync_synchronize();
    data->ready = 1;

    printf("Producer: message written. PID = %d\n", getpid());
    printf("Press Enter to clean up...");
    getchar();

    munmap(data, SHM_SIZE);
    shm_unlink(SHM_NAME);

    printf("Producer: cleaned up.\n");
    return 0;
}
