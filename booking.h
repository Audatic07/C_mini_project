#ifndef BOOKING_H
#define BOOKING_H

#include <stddef.h>
#include "train.h"

typedef unsigned long long PNR_t;

typedef struct Booking {
    PNR_t pnr;
    int train_id;
    char *passenger_name;
    int num_seats;
    int *seat_numbers;
    struct Booking *left;
    struct Booking *right;
} Booking;

typedef struct {
    Booking *root;
    size_t count;
} BookingTree;

/* BookingTree operations */
int bookingtree_init(BookingTree *tree);
Booking *booking_create(PNR_t pnr, int train_id, const char *name, int num_seats, int *seat_numbers);
int bookingtree_insert(BookingTree *tree, Booking *node);
Booking *bookingtree_search(const BookingTree *tree, PNR_t pnr);
int bookingtree_delete(BookingTree *tree, PNR_t pnr, Booking **out_deleted);
void bookingtree_inorder_print(const BookingTree *tree);
void bookingtree_destroy(BookingTree *tree);

#endif /* BOOKING_H */
