#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

#define MAX_READERS 10
#define MAX_WRITERS 3
#define BOOKS_FILE "library_books.txt"

typedef struct {
    int id;
    char title[100];
    char author[100];
    int available;
} Book;

typedef struct {
    Book* books;
    int count;
    int capacity;
    
    pthread_mutex_t mutex;    //protect readers_count
    sem_t write_mutex;    //1 writer can access/modify library at a time
    pthread_mutex_t io_mutex;  // mutex for console output
    pthread_mutex_t file_mutex;  //mutex for file operations
    int readers_count;
} Library;

extern Library library;
extern pthread_t readers[MAX_READERS];
extern pthread_t writers[MAX_WRITERS];
extern int current_readers;
extern bool writer_active[MAX_WRITERS];

//function protos
void save_books_to_file(Library* lib);
void load_books_from_file(Library* lib);
void add_book(Library* lib, const char* title, const char* author, int available);
void remove_book(Library* lib, int id);
void modify_book(Library* lib, int id);
void display_books(Library* lib);
void init_library(Library* lib, int capacity);
void cleanup_library(Library* lib);

void* reader(void* arg);
void* writer(void* arg);

void create_reader(int reader_id);
void create_writer(int writer_id);
void join_all_readers();
void join_all_writers();

#endif
