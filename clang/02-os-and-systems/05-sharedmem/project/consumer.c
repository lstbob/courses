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

// TODO: Same struct definition as producer

int main(void) {
    // TODO: shm_open without O_CREAT

    // TODO: ftruncate to SHM_SIZE

    // TODO: mmap with PROT_READ | PROT_WRITE, MAP_SHARED

    // TODO: Spin until "ready" flag is set

    // TODO: Print the message

    // TODO: munmap

    return 0;
}
