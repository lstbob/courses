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

// TODO: Define a struct with a "ready" flag and a message buffer

int main(void) {
    // TODO: shm_open with O_CREAT | O_RDWR

    // TODO: ftruncate to SHM_SIZE

    // TODO: mmap with PROT_READ | PROT_WRITE, MAP_SHARED

    // TODO: Write a message to shared memory

    // TODO: Signal "ready"

    printf("Press Enter to clean up...");
    getchar();

    // TODO: munmap and shm_unlink

    return 0;
}
