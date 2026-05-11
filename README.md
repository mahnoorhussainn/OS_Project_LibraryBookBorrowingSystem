# OS_Project_LibraryBookBorrowingSystem

Library Book Borrowing SystemThis project is a Library Management System implemented in C that addresses the classic Reader-Writer problem in concurrent computing. It demonstrates how to manage shared resources among multiple threads using POSIX synchronization primitives to ensure data consistency.

🚀 Features

ConcurrentReading: Up to 10 reader threads can access library data simultaneously. 
Exclusive Writing: Up to 3 writer threads (Librarians) have exclusive access for modifying records to prevent data race conditions.  
Persistence: All library data is stored in and retrieved from library_books.txt.  
Interactive UI: A menu-driven interface allows users to switch between Reader mode, Librarian mode, or a combined concurrent mode.  Robust Synchronization: Utilizes Mutexes and Semaphores to prevent deadlocks and starvation.  

🛠️ Technical Specifications

Language: C   
Libraries: pthread.h, semaphore.h, unistd.h, stdio.h, stdlib.h, string.h, stdbool.h   
Concurrency Limits:
Max Readers: 10  
Max Writers: 3   

System Architecture

Data Structures

Book Struct: Stores metadata including ID, title, author, and availability status.  
Library Struct: Manages the array of books and synchronization tools. 

Synchronization Strategy

Reader Access: The readers_count variable is protected by a mutex.  The first reader to arrive locks the write_mutex to block writers; the last reader to leave unlocks it.  
Writer Access: Writers must acquire the write_mutex before performing any add, remove, or modify operations.  This ensures no readers or other writers are active during updates.  

📝 Implementation Modules

init_library() / cleanup_library(): Handles resource allocation and deallocation.  load_books_from_file() / 
save_books_to_file(): Manages file I/O operations.  add_book(), remove_book(), modify_book(): Core writer-only operations.  
display_books(): A thread-safe function for readers to view inventory. 


Contributors (Section BS(CS)-4J)

23K-0613 Muhammad Ahsan Bari

23K-0535 Mahnoor Hussain
