//
// Created by Mohamad Sakkal on 27.07.25.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "garage.h"
#include "io.h"
#include "functions.h"

void show_menu() {
    printf("\n==== Parking Garage Menu ====\n");
    printf("1. Register new vehicle entry\n");
    printf("2. Log vehicle exit\n");
    printf("3. View current occupancy\n");
    printf("4. Correct log entry\n");
    printf("5. Generate end-of-day report & exit\n");
    printf("=============================\n");
}

int main() {
    Garage garage;
    init_garage(&garage);

    load_events(&garage, "events.txt");

    int choice;
    while (1) {
        show_menu();
        printf("Enter choice: ");
        scanf("%d", &choice);
        clear_input_buffer();

        if (choice == 1) {
            char plate[LICENSE_LEN];
            printf("Enter license plate: ");
            fgets(plate, LICENSE_LEN, stdin);
            plate[strcspn(plate, "\n")] = 0;
            printf("Use current time? (y/n): ");
            char c; scanf(" %c", &c); clear_input_buffer();
            time_t entry = (c == 'y' || c == 'Y') ? time(NULL) : input_time();
            if (register_entry(&garage, plate, entry) == -1)
                printf("Garage full. Cannot add more vehicles.\n");
        }
        else if (choice == 2) {
            char plate[LICENSE_LEN];
            printf("Enter license plate to exit: ");
            fgets(plate, LICENSE_LEN, stdin);
            plate[strcspn(plate, "\n")] = 0;
            printf("Use current time? (y/n): ");
            char c; scanf(" %c", &c); clear_input_buffer();
            time_t exit_time = (c == 'y' || c == 'Y') ? time(NULL) : input_time();
            if (log_exit(&garage, plate, exit_time) == -1)
                printf("Vehicle not found.\n");
        }
        else if (choice == 3) {
            view_occupancy(&garage);
        }
        else if (choice == 4) {
            printf("Correction feature: Select completed stay index or car plate.\n");
            // (use functions correct_entry_time(), correct_completed_stay(), delete_completed_stay())
        }
        else if (choice == 5) {
            generate_report(&garage, "daily_report.txt");
            exit(0);
        }
        else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}