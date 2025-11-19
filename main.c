#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "system.h"

static void seed_sample_data(SystemContext *ctx) {
    system_add_train(ctx, 101, "ExpressA", 12);
    system_add_train(ctx, 202, "InterCity", 20);
    system_add_train(ctx, 303, "SuperFast", 15);
}

static void print_menu(void) {
    printf("\n=== Train Ticket Booking ===\n");
    printf("1. List trains\n");
    printf("2. Book ticket\n");
    printf("3. Cancel ticket\n");
    printf("4. View booking (PNR)\n");
    printf("5. Staff summary (all bookings)\n");
    printf("6. Exit\n");
    printf("Choose: ");
}

int main(void) {
    SystemContext ctx;
    if (system_init(&ctx) != 0) {
        fprintf(stderr, "Failed to initialize system\n");
        return EXIT_FAILURE;
    }

    seed_sample_data(&ctx);

    while (1) {
        print_menu();
        int opt;
        if (scanf("%d", &opt) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF);
            printf("Invalid input\n");
            continue;
        }
        int tmp; while ((tmp = getchar()) != '\n' && tmp != EOF);

        if (opt == 1) {
            system_print_trains(&ctx);
        } else if (opt == 2) {
            int tid, k;
            char name[128];
            printf("Enter Train ID: ");
            if (scanf("%d", &tid) != 1) { while ((tmp = getchar()) != '\n' && tmp != EOF); printf("Invalid\n"); continue; }
            while ((tmp = getchar()) != '\n' && tmp != EOF);
            printf("Enter passenger name: ");
            if (!fgets(name, sizeof(name), stdin)) { printf("Read error\n"); continue; }
            name[strcspn(name, "\n")] = '\0';
            printf("Enter number of seats: ");
            if (scanf("%d", &k) != 1) { while ((tmp = getchar()) != '\n' && tmp != EOF); printf("Invalid\n"); continue; }
            while ((tmp = getchar()) != '\n' && tmp != EOF);

            PNR_t pnr = system_create_booking(&ctx, tid, name, k);
            if (pnr == 0) {
                printf("Booking failed\n");
            } else {
                printf("Booking successful. PNR: %llu\n", (unsigned long long)pnr);
            }
        } else if (opt == 3) {
            unsigned long long p;
            printf("Enter PNR to cancel: ");
            if (scanf("%llu", &p) != 1) { while ((tmp = getchar()) != '\n' && tmp != EOF); printf("Invalid\n"); continue; }
            while ((tmp = getchar()) != '\n' && tmp != EOF);
            int res = system_cancel_booking(&ctx, (PNR_t)p);
            if (res == 1) printf("Cancelled OK\n");
            else if (res == 0) printf("PNR not found\n");
            else printf("Error\n");
        } else if (opt == 4) {
            unsigned long long p;
            printf("Enter PNR: ");
            if (scanf("%llu", &p) != 1) { while ((tmp = getchar()) != '\n' && tmp != EOF); printf("Invalid\n"); continue; }
            while ((tmp = getchar()) != '\n' && tmp != EOF);
            Booking *b = bookingtree_search(&ctx.bookings, (PNR_t)p);
            if (!b) printf("Not found\n");
            else {
                printf("PNR: %llu | Train: %d | Name: %s | Seats: %d | SeatNos: ", (unsigned long long)b->pnr, b->train_id, b->passenger_name, b->num_seats);
                for (int i = 0; i < b->num_seats; ++i) {
                    printf("%d", b->seat_numbers ? b->seat_numbers[i] : -1);
                    if (i + 1 < b->num_seats) printf(",");
                }
                printf("\n");
            }
        } else if (opt == 5) {
            printf("=== Trains ===\n");
            system_print_trains(&ctx);
            printf("=== Bookings ===\n");
            system_print_bookings(&ctx);
        } else if (opt == 6) {
            break;
        } else {
            printf("Invalid option\n");
        }
    }

    system_destroy(&ctx);
    return EXIT_SUCCESS;
}
