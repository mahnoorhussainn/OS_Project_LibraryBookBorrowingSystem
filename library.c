#include "library.h"

Library library;
pthread_t readers[MAX_READERS];
pthread_t writers[MAX_WRITERS];
int current_readers = 0;
bool writer_active[MAX_WRITERS] = {false};

void save_books_to_file(Library* lib) {
    pthread_mutex_lock(&lib->file_mutex);
    FILE* file = fopen(BOOKS_FILE, "w");
    if (file == NULL) {
        perror("Error opening file for writing");
        pthread_mutex_unlock(&lib->file_mutex);
        return;
    }

    for (int i = 0; i < lib->count; i++) {
        fprintf(file, "%d|%s|%s|%d\n", 
                lib->books[i].id,
                lib->books[i].title,
                lib->books[i].author,
                lib->books[i].available);
    }
    fclose(file);
    pthread_mutex_unlock(&lib->file_mutex);
}

void load_books_from_file(Library* lib) {
    pthread_mutex_lock(&lib->file_mutex);
    FILE* file = fopen(BOOKS_FILE, "r");
    if (file == NULL) {
        // File doesn't exist yet, that's okay
        pthread_mutex_unlock(&lib->file_mutex);
        return;
    }

    lib->count = 0;
    char line[256];
    while (fgets(line, sizeof(line), file) && lib->count < lib->capacity) {
        Book* book = &lib->books[lib->count];
        char* token = strtok(line, "|");
        if (token) book->id = atoi(token);
        
        token = strtok(NULL, "|");
        if (token) strncpy(book->title, token, sizeof(book->title)-1);
        
        token = strtok(NULL, "|");
        if (token) strncpy(book->author, token, sizeof(book->author)-1);
        
        token = strtok(NULL, "|");
        if (token) book->available = atoi(token);
        
        lib->count++;
    }
    fclose(file);
    pthread_mutex_unlock(&lib->file_mutex);
}

void add_book(Library* lib, const char* title, const char* author, int available) {
    if (lib->count >= lib->capacity) {
        printf("LIBRARY IS FULL. CANNOT ADD MORE BOOKS.\n");
        return;
    }
    
    Book* book = &lib->books[lib->count];
    book->id = lib->count + 1;
    strncpy(book->title, title, sizeof(book->title) - 1);
    strncpy(book->author, author, sizeof(book->author) - 1);
    book->available = available;
    lib->count++;
    
    save_books_to_file(lib);  // Save after adding
    printf("\tBOOK ADDED: %s BY %s (ID: %d)\n", title, author, book->id);
}

void remove_book(Library* lib, int id) {
    if (id <= 0 || id > lib->count) {
        printf("\tINVALID BOOK ID.\n");
        return;
    }
    
    int index = id - 1;
    printf("\tREMOVING BOOK: %s (ID: %d)\n", lib->books[index].title, id);
    
    for (int i = index; i < lib->count - 1; i++) {
        lib->books[i] = lib->books[i + 1];
        lib->books[i].id = i + 1;
    }
    lib->count--;
    
    save_books_to_file(lib);  // Save after removing
}

void modify_book(Library* lib, int id) {
    if (id <= 0 || id > lib->count) {
        printf("Invalid book ID.\n");
        return;
    }
    
    int index = id - 1;
    lib->books[index].available = !lib->books[index].available;
    printf("Updated status of %s (ID: %d) to %s\n", 
          lib->books[index].title, id,
          lib->books[index].available ? "Available" : "Borrowed");
   
    save_books_to_file(lib);  // Save after adding

}

void display_books(Library* lib) {
    printf("\nCurrent Library Status (%d books):\n", lib->count);
    printf("ID  | %-30s | %-20s | Status\n", "Title", "Author");
    printf("----|--------------------------------|----------------------|--------\n");
    
    for (int i = 0; i < lib->count; i++) {
        Book* book = &lib->books[i];
        printf("%-3d | %-30s | %-20s | %s\n", 
               book->id, book->title, book->author, 
               book->available ? "Available" : "Borrowed");
    }
    printf("---------------------------------------------------------------------\n");
    printf("\n");
}

void init_library(Library* lib, int capacity) {
    lib->books = (Book*)malloc(capacity * sizeof(Book));
    lib->count = 0;
    lib->capacity = capacity;
    
    //mutexes and sempahores init
    pthread_mutex_init(&lib->mutex, NULL);
    sem_init(&lib->write_mutex,0,1); 
    pthread_mutex_init(&lib->io_mutex, NULL);
    pthread_mutex_init(&lib->file_mutex, NULL);
    lib->readers_count = 0;

    load_books_from_file(lib);  // load existing books

}

void cleanup_library(Library* lib) {
    save_books_to_file(lib);  // save then exit
    free(lib->books);
    pthread_mutex_destroy(&lib->mutex);
    sem_destroy(&lib->write_mutex);
    pthread_mutex_destroy(&lib->io_mutex);
    pthread_mutex_destroy(&lib->file_mutex);
}
