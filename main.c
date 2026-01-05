#include <stdio.h>
#include <stdlib.h>

#include "book.h"
#include "stats.h"
#include "menu.h"
#include "ui.h"

BookNode* libraryHead = NULL;
int bookCount = 0;

void displayMainMenu() {
    printf("\n=== LIBRARY MANAGEMENT SYSTEM (DYNAMIC VERSION) ===\n");
    printf("1. Book Management\n");
    printf("2. Statistics\n");
    printf("3. Exit\n");
}

void bookManagementMenu(BookNode** head, int *bookCount) {
    int choice;
    do {
        printf("\n=== BOOK MANAGEMENT ===\n");
        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book\n");
        printf("4. Edit Book\n");
        printf("5. Delete Book\n");
        printf("6. Sort Books\n");
        printf("7. Borrow/Return Book\n");
        printf("8. Return to Main Menu\n");

        choice = readInt("Enter your choice: ", 1, 8);

        switch(choice) {
            case 1: addBook(head, bookCount); break;
            case 2: displayAllBooks(*head); break;
            case 3: searchBook(*head); break;
            case 4: editBook(*head); break;
            case 5: deleteBook(head, bookCount); break;
            case 6: sortBooks(*head); break;
            case 7: toggleBookStatus(*head); break;
            case 8: printf("Returning to main menu...\n"); break;
        }

        pauseConsole();
    } while(choice != 8);
}

void addSampleBooks() {
    Book book1 = {1, "The C Programming Language", "Brian Kernighan & Dennis Ritchie", 1978, 45.50f, AVAILABLE};
    Book book2 = {2, "Clean Code", "Robert C. Martin", 2008, 55.00f, BORROWED};
    Book book3 = {3, "Introduction to Algorithms", "Thomas H. Cormen", 2009, 85.75f, AVAILABLE};

    BookNode* node1 = createBookNode(book1);
    BookNode* node2 = createBookNode(book2);
    BookNode* node3 = createBookNode(book3);

    if (node1 && node2 && node3) {
        libraryHead = node1;
        node1->next = node2;
        node2->next = node3;
        bookCount = 3;
        printf("Added 3 sample books to library.\n");
    } else {
        if (node1) free(node1);
        if (node2) free(node2);
        if (node3) free(node3);
        printf("Failed to add sample books due to memory allocation.\n");
    }
}

int main() {
    addSampleBooks();

    int choice;
    do {
        displayMainMenu();
        choice = readInt("Enter your choice: ", 1, 3);

        switch(choice) {
            case 1:
                bookManagementMenu(&libraryHead, &bookCount);
                break;
            case 2:
                showStatistics(libraryHead);
                pauseConsole();
                break;
            case 3:
                printf("Exiting program. Goodbye!\n");
                freeLibrary(libraryHead);
                break;
        }
    } while(choice != 3);

    return 0;
}
