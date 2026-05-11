#include "library.h"

void* writer(void* arg) {
    int writer_id = *((int*)arg);
    Library* lib = &library;
    writer_active[writer_id-1] = true;
    
    while (1) {
        pthread_mutex_lock(&lib->io_mutex);

        printf("\n\nLIBRARIAN %d MENU:\n", writer_id);
        printf("\t1. ADD A BOOK\n");
        printf("\t2. REMOVE A BOOK\n");
        printf("\t3. MODIFY BOOK STATUS\n");
        printf("\t4. VIEW ALL BOOKS\n");
        printf("\t5. EXIT LIBRARIAN MODE\n");
        printf("ENTER CHOICE: ");
        
        int choice;
        scanf("%d", &choice);
        
        if (choice == 5) {
            printf("\n............LIBRARIAN %d SIGNING OFF...........\n", writer_id);
            break;
        }
        
        // enter cs
        sem_wait(&lib->write_mutex);
        
        switch(choice) {
            case 1: {  // Add book
                char title[100], author[100];
                printf("\nEnter book title: ");
                scanf(" %[^\n]", title);
                printf("Enter author name: ");
                scanf(" %[^\n]", author);
                add_book(lib, title, author, 1);
                break;
            }
            case 2: {  // Remove book
                display_books(lib);
                printf("Enter book ID to remove: ");
                int id;
                scanf("%d", &id);
                remove_book(lib, id);
                break;
            }
            case 3: {  // Modify status
                display_books(lib);
                printf("Enter book ID to modify status: ");
                int id;
                scanf("%d", &id);
                modify_book(lib, id);
                break;
            }
            case 4: {  // View 
                display_books(lib);
                break;
            }
            default:
                printf("Invalid choice.\n");
        }
        
        // exit cs
        sem_post(&lib->write_mutex);
        pthread_mutex_unlock(&lib->io_mutex);

    }
    pthread_mutex_unlock(&lib->io_mutex);   //wrote it here for case 5 on exiting 
    writer_active[writer_id-1] = false;
    free(arg);  
    return NULL;
}

void create_writer(int writer_id) {
    if (writer_id < 1 || writer_id > MAX_WRITERS) {
        printf("Invalid Librarian ID. Must be between 1 and %d.\n", MAX_WRITERS);
        return;
    }
    
    if (writer_active[writer_id-1]) {
        printf("Librarian %d is already active.\n", writer_id);
        return;
    }
    
    int* arg = malloc(sizeof(int));
    *arg = writer_id;
    if (pthread_create(&writers[writer_id-1], NULL, writer, arg) != 0) {
        printf("Failed to create writer thread\n");
        free(arg);
        return;
    }
    writer_active[writer_id-1] = true;
}

void join_all_writers() {
    for (int i = 0; i < MAX_WRITERS; i++) {
        if (writer_active[i]) {
            pthread_join(writers[i], NULL);
            writer_active[i] = false;
        }
    }
}
