#include "train.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define TRAINLIST_GROW_FACTOR 2

static char *strdup_safe(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s);
    char *p = malloc(n + 1);
    if (p) memcpy(p, s, n + 1);
    return p;
}

int trainlist_init(TrainList *list, size_t initial_capacity) {
    if (!list) return -1;
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
    if (initial_capacity == 0) initial_capacity = 4;
    list->items = calloc(initial_capacity, sizeof(Train));
    if (!list->items) return -1;
    list->capacity = initial_capacity;
    return 0;
}

int trainlist_add(TrainList *list, int train_id, const char *name, int capacity) {
    if (!list || capacity <= 0 || !name) return -1;
    if (list->count >= list->capacity) {
        size_t newcap = list->capacity * TRAINLIST_GROW_FACTOR;
        Train *tmp = realloc(list->items, newcap * sizeof(Train));
        if (!tmp) return -1;
        list->items = tmp;
        for (size_t i = list->capacity; i < newcap; ++i) {
            memset(&list->items[i], 0, sizeof(Train));
        }
        list->capacity = newcap;
    }
    Train *t = &list->items[list->count];
    t->train_id = train_id;
    t->name = strdup_safe(name);
    if (!t->name) return -1;
    t->capacity = capacity;
    t->seats_booked = 0;
    t->seats = calloc((size_t)capacity + 1, sizeof(unsigned char));
    if (!t->seats) {
        free(t->name);
        t->name = NULL;
        return -1;
    }
    list->count++;
    return 0;
}

Train *trainlist_find(const TrainList *list, int train_id) {
    if (!list) return NULL;
    for (size_t i = 0; i < list->count; ++i) {
        if (list->items[i].train_id == train_id) return &((Train*)list->items)[i];
    }
    return NULL;
}

void trainlist_print(const TrainList *list) {
    if (!list) return;
    printf("ID\tName\t\tCapacity\tAvailable\n");
    for (size_t i = 0; i < list->count; ++i) {
        const Train *t = &list->items[i];
        int avail = t->capacity - t->seats_booked;
        printf("%d\t%-15s\t%d\t\t%d\n", t->train_id, t->name ? t->name : "(null)", t->capacity, avail);
    }
}

void trainlist_destroy(TrainList *list) {
    if (!list) return;
    for (size_t i = 0; i < list->count; ++i) {
        Train *t = &list->items[i];
        if (t->name) { free(t->name); t->name = NULL; }
        if (t->seats) { free(t->seats); t->seats = NULL; }
        t->capacity = 0;
        t->seats_booked = 0;
    }
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

int train_available_seats(const Train *train) {
    if (!train) return 0;
    return train->capacity - train->seats_booked;
}

int train_reserve_seats(Train *train, int k, int **out_seat_numbers) {
    if (!train || k <= 0 || !out_seat_numbers) return -1;
    int avail = train_available_seats(train);
    if (avail < k) return -1;
    int *alloc = malloc((size_t)k * sizeof(int));
    if (!alloc) return -1;
    int found = 0;
    for (int i = 1; i <= train->capacity && found < k; ++i) {
        if (train->seats[i] == 0) {
            train->seats[i] = 1;
            alloc[found++] = i;
        }
    }
    if (found != k) {
        for (int i = 0; i < found; ++i) {
            train->seats[alloc[i]] = 0;
        }
        free(alloc);
        return -1;
    }
    train->seats_booked += k;
    *out_seat_numbers = alloc;
    return 0;
}

int train_free_seats(Train *train, const int *seat_numbers, int k) {
    if (!train || !seat_numbers || k <= 0) return 0;
    int freed = 0;
    for (int i = 0; i < k; ++i) {
        int s = seat_numbers[i];
        if (s >= 1 && s <= train->capacity && train->seats[s] == 1) {
            train->seats[s] = 0;
            freed++;
        }
    }
    train->seats_booked -= freed;
    if (train->seats_booked < 0) train->seats_booked = 0;
    return freed;
}
