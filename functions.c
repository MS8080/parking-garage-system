#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "functions.h"

double calculate_fee(time_t entry, time_t exit) {
    double diff_hours = ceil(difftime(exit, entry) / 3600.0);
    return diff_hours * 2.0;
}

time_t input_time() {
    int day, month, year, hour, minute;
    printf("Enter date and time (YYYY MM DD HH MM): ");
    scanf("%d %d %d %d %d", &year, &month, &day, &hour, &minute);
    clear_input_buffer();

    struct tm tm_time = {0};
    tm_time.tm_year = year - 1900;
    tm_time.tm_mon = month - 1;
    tm_time.tm_mday = day;
    tm_time.tm_hour = hour;
    tm_time.tm_min = minute;
    tm_time.tm_sec = 0;

    return mktime(&tm_time);
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}