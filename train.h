#ifndef TRAIN_H
#define TRAIN_H

#include <stddef.h>

typedef struct {
    int train_id;
    char *name;               /* heap-allocated */
    int capacity;             /* total seats */
    unsigned char *seats;     /* 1-based indexing, 0 free, 1 booked */
    int seats_booked;
} Train;

typedef struct {
    Train *items;             /* dynamic array */
    size_t count;
    size_t capacity;
} TrainList;

/* TrainList management */
int trainlist_init(TrainList *list, size_t initial_capacity);
int trainlist_add(TrainList *list, int train_id, const char *name, int capacity);
Train *trainlist_find(const TrainList *list, int train_id);
void trainlist_print(const TrainList *list);
void trainlist_destroy(TrainList *list);

/* Seat operations */
int train_reserve_seats(Train *train, int k, int **out_seat_numbers);
int train_free_seats(Train *train, const int *seat_numbers, int k);
int train_available_seats(const Train *train);

#endif /* TRAIN_H */
