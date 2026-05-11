#include "library.h"

int main() {
    init_library(&library, 20);
    system("cls");
    printf("**************************************************************\n");
    printf("*                                                            *\n");
    printf("*                   LIBRARY MANAGEMENT SYSTEM                *\n");
    printf("*                                                            *\n");
    printf("**************************************************************\n\n");

    while (1) {
        printf("\n\nMAIN MENU:\n");
        printf("\t1. READER MODE ONLY\n");
        printf("\t2. LIBRARIAN MODE ONLY\n");
        printf("\t3. BOTH READERS AND LIBRARIANS\n");
        printf("\t4. VIEW LIBRARY STATUS\n");
        printf("\t5. EXIT\n");
        printf("ENTER CHOICE: ");
        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: {  // Reader Mode Only
                printf("\nEnter number of readers (1-%d): ", MAX_READERS);
                int num_readers;
                scanf("%d", &num_readers);
                
                if (num_readers < 1 || num_readers > MAX_READERS) {
                    printf("Invalid number of readers\n");
                    break;
                }
                
                for (int i = 0; i < num_readers; i++) {
                    create_reader(i+1);
                }
                join_all_readers();
                break;
            }
            case 2: {  // Writer Mode Only
                printf("\n\n..........ACTIVATING ALL %d LIBRARIANS.........\n", MAX_WRITERS);
                
                for (int i = 1; i <= MAX_WRITERS; i++) {
                    create_writer(i);
                }
                join_all_writers();
                break;
            }
            case 3: {  // Both Readers and Writers
                printf("\nEnter number of readers (1-%d): ", MAX_READERS);
                int num_readers;
                scanf("%d", &num_readers);
                
                if (num_readers < 1 || num_readers > MAX_READERS) {
                    printf("Invalid number of readers\n");
                    break;
                }
                
                for (int i = 0; i < num_readers; i++) {
                    create_reader(i+1);
                }
                for (int i = 1; i <= MAX_WRITERS; i++) {
                    create_writer(i);
                }
                
                // Wait for all threads
                join_all_readers();
                join_all_writers();
                break;
            }
            case 4: {
                display_books(&library);
                break;
            }
            case 5: {
                printf("\n\n...........................EXITING............................\n");
                printf("\n\n**************************************************************\n");
                printf("*                         THANK-YOU                          *\n" );
                printf("**************************************************************\n\n");

                cleanup_library(&library);
                return 0;
            }
            default:
                printf("Invalid choice.\n");
        }
    }
}