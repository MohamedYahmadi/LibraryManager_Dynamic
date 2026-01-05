#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "book.h"
#include "ui.h"

BookNode* createBookNode(Book book) {
    BookNode* newNode = (BookNode*)malloc(sizeof(BookNode));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    newNode->book = book;
    newNode->next = NULL;
    return newNode;
}

void addBook(BookNode** head, int *bookCount) {
    Book newBook;
    newBook.id = *bookCount + 1;

    readLine("Enter book title: ", newBook.title, MAX_STRING);
    readLine("Enter author: ", newBook.author, MAX_STRING);
    newBook.year = readInt("Enter publication year: ", 0, 3000);
    newBook.price = readFloat("Enter price: ", 0.0f, 1000000.0f);

    newBook.status = AVAILABLE;

    BookNode* newNode = createBookNode(newBook);
    if (newNode == NULL) return;

    if (*head == NULL) {
        *head = newNode;
    } else {
        BookNode* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    (*bookCount)++;
    printf("Book added successfully! ID: %d\n", newBook.id);
}

void displayBook(Book book) {
    printf("ID: %d | Title: %s | Author: %s | Year: %d | Price: %.2f | Status: %s\n",
           book.id, book.title, book.author, book.year, book.price,
           book.status == AVAILABLE ? "Available" : "Borrowed");
}

void displayAllBooks(BookNode* head) {
    if (head == NULL) {
        printf("No books in the library.\n");
        return;
    }

    printf("\n=== ALL BOOKS ===\n");
    BookNode* current = head;
    int count = 0;
    while (current != NULL) {
        displayBook(current->book);
        current = current->next;
        count++;
    }
    printf("Total: %d books\n", count);
}

void searchBook(BookNode* head) {
    if (head == NULL) {
        printf("No books in the library.\n");
        return;
    }

    printf("\nSearch by:\n");
    printf("1. Title\n");
    printf("2. Author\n");
    printf("3. ID\n");

    int choice = readInt("Enter choice: ", 1, 3);

    char searchTerm[MAX_STRING];
    int searchId;
    int found = 0;

    BookNode* current = head;

    switch(choice) {
        case 1:
            readLine("Enter title to search: ", searchTerm, MAX_STRING);
            while (current != NULL) {
                if (strstr(current->book.title, searchTerm) != NULL) {
                    displayBook(current->book);
                    found = 1;
                }
                current = current->next;
            }
            break;
        case 2:
            readLine("Enter author to search: ", searchTerm, MAX_STRING);
            while (current != NULL) {
                if (strstr(current->book.author, searchTerm) != NULL) {
                    displayBook(current->book);
                    found = 1;
                }
                current = current->next;
            }
            break;
        case 3:
            searchId = readInt("Enter ID to search: ", 1, 1000000000);
            while (current != NULL) {
                if (current->book.id == searchId) {
                    displayBook(current->book);
                    found = 1;
                    break;
                }
                current = current->next;
            }
            break;
    }

    if (!found) {
        printf("No books found.\n");
    }
}

BookNode* getBookById(BookNode* head, int id) {
    BookNode* current = head;
    while (current != NULL) {
        if (current->book.id == id) return current;
        current = current->next;
    }
    return NULL;
}

void editBook(BookNode* head) {
    if (head == NULL) {
        printf("No books in the library.\n");
        return;
    }

    int id = readInt("Enter book ID to edit: ", 1, 1000000000);

    BookNode* bookNode = getBookById(head, id);
    if (bookNode == NULL) {
        printf("Book with ID %d not found.\n", id);
        return;
    }

    printf("Editing Book ID %d:\n", id);

    char prompt[256];

    snprintf(prompt, sizeof(prompt), "New title (current: %s): ", bookNode->book.title);
    readLine(prompt, bookNode->book.title, MAX_STRING);

    snprintf(prompt, sizeof(prompt), "New author (current: %s): ", bookNode->book.author);
    readLine(prompt, bookNode->book.author, MAX_STRING);

    snprintf(prompt, sizeof(prompt), "New year (current: %d): ", bookNode->book.year);
    bookNode->book.year = readInt(prompt, 0, 3000);

    snprintf(prompt, sizeof(prompt), "New price (current: %.2f): ", bookNode->book.price);
    bookNode->book.price = readFloat(prompt, 0.0f, 1000000.0f);

    printf("Book updated successfully!\n");
}

void deleteBook(BookNode** head, int *bookCount) {
    if (*head == NULL) {
        printf("No books in the library.\n");
        return;
    }

    int id = readInt("Enter book ID to delete: ", 1, 1000000000);

    BookNode* current = *head;
    BookNode* prev = NULL;

    while (current != NULL && current->book.id != id) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Book with ID %d not found.\n", id);
        return;
    }

    int confirm = readInt("Confirm delete? (1=Yes, 2=No): ", 1, 2);
    if (confirm == 2) {
        printf("Delete cancelled.\n");
        return;
    }

    if (prev == NULL) {
        *head = current->next;
    } else {
        prev->next = current->next;
    }

    free(current);
    (*bookCount)--;
    printf("Book deleted successfully!\n");
}

void sortBooks(BookNode* head) {
    if (head == NULL || head->next == NULL) {
        printf("Not enough books to sort.\n");
        return;
    }

    printf("\nSort by:\n");
    printf("1. Title\n");
    printf("2. Author\n");
    printf("3. Year\n");
    printf("4. Price\n");

    int choice = readInt("Enter choice: ", 1, 4);

    int swapped;
    BookNode* ptr1;
    BookNode* lptr = NULL;

    do {
        swapped = 0;
        ptr1 = head;

        while (ptr1->next != lptr) {
            int shouldSwap = 0;

            switch(choice) {
                case 1:
                    if (strcmp(ptr1->book.title, ptr1->next->book.title) > 0) shouldSwap = 1;
                    break;
                case 2:
                    if (strcmp(ptr1->book.author, ptr1->next->book.author) > 0) shouldSwap = 1;
                    break;
                case 3:
                    if (ptr1->book.year > ptr1->next->book.year) shouldSwap = 1;
                    break;
                case 4:
                    if (ptr1->book.price > ptr1->next->book.price) shouldSwap = 1;
                    break;
            }

            if (shouldSwap) {
                Book temp = ptr1->book;
                ptr1->book = ptr1->next->book;
                ptr1->next->book = temp;
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("Books sorted successfully!\n");
    displayAllBooks(head);
}

void toggleBookStatus(BookNode* head) {
    if (head == NULL) {
        printf("No books in the library.\n");
        return;
    }

    int id = readInt("Enter book ID to borrow/return: ", 1, 1000000000);

    BookNode* node = getBookById(head, id);
    if (node == NULL) {
        printf("Book with ID %d not found.\n", id);
        return;
    }

    node->book.status = (node->book.status == AVAILABLE) ? BORROWED : AVAILABLE;
    printf("Status updated: %s\n", node->book.status == AVAILABLE ? "Available" : "Borrowed");
}

void freeLibrary(BookNode* head) {
    BookNode* current = head;
    BookNode* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}
