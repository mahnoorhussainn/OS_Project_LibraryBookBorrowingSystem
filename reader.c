#include "library.h"

void* reader(void* arg) {
    int reader_id = *((int*)arg);
    Library* lib = &library;
    
    //enter cs
    pthread_mutex_lock(&lib->io_mutex);

    pthread_mutex_lock(&lib->mutex);
    lib->readers_count++;
    if (lib->readers_count == 1) {
        sem_wait(&lib->write_mutex);
    }
    pthread_mutex_unlock(&lib->mutex);
    
    //cs
    printf("\n\n.............READER %d IS BROWSING............\n", reader_id);
    display_books(lib);
    usleep(500000);  
    
    //exit cs
    pthread_mutex_lock(&lib->mutex);
    lib->readers_count--;
    if (lib->readers_count == 0) {
        sem_post(&lib->write_mutex);
    }
    pthread_mutex_unlock(&lib->mutex);
    
    printf("..........READER %d FINISHED BROWSING..........\n", reader_id);
    pthread_mutex_unlock(&lib->io_mutex);

    free(arg); 
    return NULL;
}

void create_reader(int reader_id) {
    if (current_readers >= MAX_READERS) {
        printf("Maximum number of readers reached.\n");
        return;
    }
    
    int* arg = malloc(sizeof(int));
    *arg = reader_id;
    if (pthread_create(&readers[current_readers], NULL, reader, arg) != 0) {
        printf("Failed to create reader thread\n");
        free(arg);
        return;
    }
    current_readers++;
}

void join_all_readers() {
    for (int i = 0; i < current_readers; i++) {
        pthread_join(readers[i], NULL);
    }
    current_readers = 0;
}
