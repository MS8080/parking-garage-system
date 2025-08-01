#ifndef GARAGE_H
#define GARAGE_H

#include <time.h>

#define MAX_CAPACITY 100
#define LICENSE_LEN 16

typedef struct {
    char license[LICENSE_LEN];
    time_t entry_time;
} Vehicle;

typedef struct {
    char license[LICENSE_LEN];
    time_t entry_time;
    time_t exit_time;
    double fee;
} CompletedStay;

typedef struct {
    Vehicle vehicles[MAX_CAPACITY];
    int current_count;
    CompletedStay history[1000];
    int history_count;
    double total_revenue;
} Garage;

void init_garage(Garage *g);
int find_vehicle_index(const Garage *g, const char *plate);
int register_entry(Garage *g, const char *plate, time_t entry_time);
int log_exit(Garage *g, const char *plate, time_t exit_time);
void view_occupancy(const Garage *g);
void correct_entry_time(Garage *g, const char *plate, time_t new_time);
void correct_completed_stay(Garage *g, int index, time_t new_entry, time_t new_exit);
void delete_completed_stay(Garage *g, int index);

#endif