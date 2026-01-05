#include <stdio.h>
#include "stats.h"

void showStatistics(BookNode* head) {
    int total = 0;
    int available = 0;

    BookNode* current = head;
    while (current != NULL) {
        total++;
        if (current->book.status == AVAILABLE) {
            available++;
        }
        current = current->next;
    }

    printf("\n=== LIBRARY STATISTICS ===\n");
    printf("Total books: %d\n", total);
    printf("Available books: %d\n", available);
    printf("Borrowed books: %d\n", total - available);

    if (total > 0) {
        float availabilityRate = (float)available / total * 100;
        printf("Availability rate: %.2f%%\n", availabilityRate);
    } else {
        printf("Availability rate: 0%%\n");
    }
}
