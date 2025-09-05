// This file contains the lock API
// read it carefully to use the lock properly.

#include <stdint.h>

// Initialize the lock with password length of numcount
void lock_init(uint32_t numcount);

// Supply a number to the lock (number is between 0 to 99 included)
void lock_put(uint32_t number);

// Try to open the lock using the sequence of numbers given with lock_put()
// return non-zero if the lock opens successfully 
uint8_t lock_open();

