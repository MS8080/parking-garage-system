//
// Created by Mohamad Sakkal on 27.07.25.
//
#include "unity.h"
#include "../garage.h"
#include "../functions.h"

Garage garage;

void setUp(void) {
    init_garage(&garage);
}

void tearDown(void) {}

/* Test adding a vehicle */
void test_register_entry(void) {
    time_t now = time(NULL);
    int result = register_entry(&garage, "ABC123", now);
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(1, garage.current_count);
    TEST_ASSERT_EQUAL_STRING("ABC123", garage.vehicles[0].license);
}

/* Test garage full */
void test_register_entry_full(void) {
    time_t now = time(NULL);
    for (int i = 0; i < MAX_CAPACITY; i++) {
        char plate[16];
        sprintf(plate, "CAR%d", i);
        register_entry(&garage, plate, now);
    }
    int result = register_entry(&garage, "EXTRA1", now);
    TEST_ASSERT_EQUAL(-1, result);
}

/* Test logging exit */
void test_log_exit(void) {
    time_t entry = time(NULL) - 3600; // 1 hour ago
    register_entry(&garage, "XYZ789", entry);
    time_t exit = time(NULL);
    int result = log_exit(&garage, "XYZ789", exit);
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(0, garage.current_count);
    TEST_ASSERT_EQUAL(1, garage.history_count);
}

/* Test log_exit for non-existent vehicle */
void test_log_exit_not_found(void) {
    int result = log_exit(&garage, "NOTEXIST", time(NULL));
    TEST_ASSERT_EQUAL(-1, result);
}

/* Test correcting entry time */
void test_correct_entry_time(void) {
    time_t old_time = time(NULL) - 7200;
    time_t new_time = time(NULL) - 3600;
    register_entry(&garage, "EDITCAR", old_time);
    correct_entry_time(&garage, "EDITCAR", new_time);
    TEST_ASSERT_EQUAL(new_time, garage.vehicles[0].entry_time);
}

/* Test correcting completed stay */
void test_correct_completed_stay(void) {
    time_t entry = time(NULL) - 7200;
    time_t exit = time(NULL) - 3600;
    register_entry(&garage, "COMPLETE", entry);
    log_exit(&garage, "COMPLETE", exit);

    time_t new_entry = time(NULL) - 5400;
    time_t new_exit = time(NULL);
    correct_completed_stay(&garage, 0, new_entry, new_exit);
    TEST_ASSERT_EQUAL(new_entry, garage.history[0].entry_time);
    TEST_ASSERT_EQUAL(new_exit, garage.history[0].exit_time);
}

/* Test deleting completed stay */
void test_delete_completed_stay(void) {
    time_t entry = time(NULL) - 3600;
    register_entry(&garage, "DELETE1", entry);
    log_exit(&garage, "DELETE1", time(NULL));
    delete_completed_stay(&garage, 0);
    TEST_ASSERT_EQUAL(0, garage.history_count);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_register_entry);
    RUN_TEST(test_register_entry_full);
    RUN_TEST(test_log_exit);
    RUN_TEST(test_log_exit_not_found);
    RUN_TEST(test_correct_entry_time);
    RUN_TEST(test_correct_completed_stay);
    RUN_TEST(test_delete_completed_stay);
    return UNITY_END();
}