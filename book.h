#ifndef BOOK_H
#define BOOK_H

#define MAX_STRING 100

typedef enum {
    AVAILABLE,
    BORROWED
} Availability;

typedef struct {
    int id;
    char title[MAX_STRING];
    char author[MAX_STRING];
    int year;
    float price;
    Availability status;
} Book;

typedef struct BookNode {
    Book book;
    struct BookNode* next;
} BookNode;

BookNode* createBookNode(Book book);
void addBook(BookNode** head, int *bookCount);
void displayBook(Book book);
void displayAllBooks(BookNode* head);
void searchBook(BookNode* head);
void editBook(BookNode* head);
void deleteBook(BookNode** head, int *bookCount);
void sortBooks(BookNode* head);
void freeLibrary(BookNode* head);
BookNode* getBookById(BookNode* head, int id);

/* New: makes “Disponible/Emprunt” usable from the interface */
void toggleBookStatus(BookNode* head);

#endif
