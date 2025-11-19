#include "system.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int system_init(SystemContext *ctx) {
    if (!ctx) return -1;
    if (trainlist_init(&ctx->trains, 4) != 0) return -1;
    if (bookingtree_init(&ctx->bookings) != 0) {
        trainlist_destroy(&ctx->trains);
        return -1;
    }
    ctx->next_pnr = 100000ULL;
    return 0;
}

void system_destroy(SystemContext *ctx) {
    if (!ctx) return;
    bookingtree_destroy(&ctx->bookings);
    trainlist_destroy(&ctx->trains);
    ctx->next_pnr = 0;
}

int system_add_train(SystemContext *ctx, int train_id, const char *name, int capacity) {
    if (!ctx || !name) return -1;
    return trainlist_add(&ctx->trains, train_id, name, capacity);
}

static PNR_t generate_pnr(SystemContext *ctx) {
    return ctx->next_pnr++;
}

PNR_t system_create_booking(SystemContext *ctx, int train_id, const char *passenger_name, int num_seats) {
    if (!ctx || !passenger_name || num_seats <= 0) return 0;
    Train *t = trainlist_find(&ctx->trains, train_id);
    if (!t) {
        fprintf(stderr, "Train %d not found\n", train_id);
        return 0;
    }
    if (train_available_seats(t) < num_seats) {
        fprintf(stderr, "Not enough seats. Available=%d\n", train_available_seats(t));
        return 0;
    }
    int *seat_numbers = NULL;
    if (train_reserve_seats(t, num_seats, &seat_numbers) != 0) {
        fprintf(stderr, "Failed to reserve seats\n");
        return 0;
    }
    PNR_t pnr = generate_pnr(ctx);
    Booking *b = booking_create(pnr, train_id, passenger_name, num_seats, seat_numbers);
    if (!b) {
        train_free_seats(t, seat_numbers, num_seats);
        free(seat_numbers);
        return 0;
    }
    if (bookingtree_insert(&ctx->bookings, b) != 0) {
        train_free_seats(t, seat_numbers, num_seats);
        free(seat_numbers);
        if (b->passenger_name) free(b->passenger_name);
        free(b);
        return 0;
    }
    return pnr;
}

int system_cancel_booking(SystemContext *ctx, PNR_t pnr) {
    if (!ctx || pnr == 0) return -1;
    Booking *deleted = NULL;
    if (bookingtree_delete(&ctx->bookings, pnr, &deleted) != 0) {
        return 0; /* not found */
    }
    Train *t = trainlist_find(&ctx->trains, deleted->train_id);
    if (t && deleted->seat_numbers && deleted->num_seats > 0) {
        train_free_seats(t, deleted->seat_numbers, deleted->num_seats);
    }
    if (deleted->passenger_name) free(deleted->passenger_name);
    if (deleted->seat_numbers) free(deleted->seat_numbers);
    free(deleted);
    return 1;
}

void system_print_trains(const SystemContext *ctx) {
    if (!ctx) return;
    trainlist_print(&ctx->trains);
}

void system_print_bookings(const SystemContext *ctx) {
    if (!ctx) return;
    bookingtree_inorder_print(&ctx->bookings);
}
