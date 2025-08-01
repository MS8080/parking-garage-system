#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <time.h>

/**
 * Calculates parking fee.
 * @param entry - entry timestamp
 * @param exit - exit timestamp
 * @return fee in euros
 */
double calculate_fee(time_t entry, time_t exit);

/**
 * Reads a date/time from user input.
 * @return time_t value of entered date/time
 */
time_t input_time();

/**
 * Clears leftover characters from input buffer (to avoid scanf/fgets issues).
 */
void clear_input_buffer();

#endif