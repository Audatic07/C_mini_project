#ifndef SYSTEM_H
#define SYSTEM_H

#include "train.h"
#include "booking.h"

typedef struct {
    TrainList trains;
    BookingTree bookings;
    PNR_t next_pnr;
} SystemContext;

/* lifecycle */
int system_init(SystemContext *ctx);
void system_destroy(SystemContext *ctx);

/* high-level ops */
int system_add_train(SystemContext *ctx, int train_id, const char *name, int capacity);
PNR_t system_create_booking(SystemContext *ctx, int train_id, const char *passenger_name, int num_seats);
int system_cancel_booking(SystemContext *ctx, PNR_t pnr);

/* utilities */
void system_print_trains(const SystemContext *ctx);
void system_print_bookings(const SystemContext *ctx);

#endif /* SYSTEM_H */
