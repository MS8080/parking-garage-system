//
// Created by Mohamad Sakkal on 27.07.25.
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "io.h"
#include "functions.h"

void load_events(Garage *g, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) { printf("No input file found.\n"); return; }

    char type;
    int year, month, day, hour, minute;
    char plate[LICENSE_LEN];

    while (fscanf(fp, " %c %d %d %d %d %d %s", &type, &year, &month, &day, &hour, &minute, plate) == 7) {
        struct tm tm_time = {0};
        tm_time.tm_year = year - 1900;
        tm_time.tm_mon = month - 1;
        tm_time.tm_mday = day;
        tm_time.tm_hour = hour;
        tm_time.tm_min = minute;
        time_t t = mktime(&tm_time);

        if (type == 'E') {
            register_entry(g, plate, t);
        } else if (type == 'X') {
            log_exit(g, plate, t);
        }
    }

    fclose(fp);
    printf("Events loaded from %s\n", filename);
}

void generate_report(const Garage *g, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) { printf("Error creating report file.\n"); return; }

    fprintf(fp, "=== Daily Parking Report ===\n");
    fprintf(fp, "Total cars served: %d\n", g->history_count);
    fprintf(fp, "Total revenue: €%.2f\n", g->total_revenue);
    fprintf(fp, "\nCars that did not exit before closing:\n");
    for (int i = 0; i < g->current_count; i++) {
        fprintf(fp, "- %s (entered at %s)", g->vehicles[i].license, ctime(&g->vehicles[i].entry_time));
    }

    fclose(fp);
    printf("Report generated: %s\n", filename);
}