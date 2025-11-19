#include "booking.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* Helper to duplicate string */
static char *dup_str(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s);
    char *p = malloc(n + 1);
    if (p) memcpy(p, s, n + 1);
    return p;
}

int bookingtree_init(BookingTree *tree) {
    if (!tree) return -1;
    tree->root = NULL;
    tree->count = 0;
    return 0;
}

Booking *booking_create(PNR_t pnr, int train_id, const char *name, int num_seats, int *seat_numbers) {
    if (!name || num_seats < 0) return NULL;
    Booking *b = malloc(sizeof(Booking));
    if (!b) return NULL;
    b->pnr = pnr;
    b->train_id = train_id;
    b->passenger_name = dup_str(name);
    if (!b->passenger_name) { free(b); return NULL; }
    b->num_seats = num_seats;
    b->seat_numbers = seat_numbers; /* ownership transferred */
    b->left = b->right = NULL;
    return b;
}

/* Internal recursive insert; returns new subtree root or NULL on allocation failure */
static Booking *insert_node(Booking *root, Booking *node, int *status) {
    if (!root) {
        if (node) {
            *status = 0;
            return node;
        } else {
            *status = -1;
            return NULL;
        }
    }
    if (node->pnr < root->pnr) {
        root->left = insert_node(root->left, node, status);
    } else {
        root->right = insert_node(root->right, node, status);
    }
    return root;
}

int bookingtree_insert(BookingTree *tree, Booking *node) {
    if (!tree || !node) return -1;
    int status = -1;
    tree->root = insert_node(tree->root, node, &status);
    if (status == 0) {
        tree->count++;
        return 0;
    }
    return -1;
}

Booking *bookingtree_search(const BookingTree *tree, PNR_t pnr) {
    if (!tree) return NULL;
    Booking *cur = tree->root;
    while (cur) {
        if (pnr == cur->pnr) return cur;
        if (pnr < cur->pnr) cur = cur->left;
        else cur = cur->right;
    }
    return NULL;
}

/* find minimum in subtree */
static Booking *booking_min(Booking *node) {
    while (node && node->left) node = node->left;
    return node;
}

/* Recursive delete: returns new subtree root; out_deleted set to removed node pointer (caller frees it) */
static Booking *delete_node(Booking *root, PNR_t pnr, Booking **out_deleted) {
    if (!root) return NULL;
    if (pnr < root->pnr) {
        root->left = delete_node(root->left, pnr, out_deleted);
    } else if (pnr > root->pnr) {
        root->right = delete_node(root->right, pnr, out_deleted);
    } else {
        /* found */
        if (!root->left) {
            Booking *r = root->right;
            root->left = root->right = NULL;
            *out_deleted = root;
            return r;
        } else if (!root->right) {
            Booking *l = root->left;
            root->left = root->right = NULL;
            *out_deleted = root;
            return l;
        } else {
            /* two children: swap with inorder successor */
            Booking *succ = booking_min(root->right);
            /* swap content except pointers */
            PNR_t tmp_pnr = root->pnr;
            char *tmp_name = root->passenger_name;
            int tmp_train = root->train_id;
            int tmp_num = root->num_seats;
            int *tmp_seats = root->seat_numbers;

            root->pnr = succ->pnr;
            root->passenger_name = succ->passenger_name;
            root->train_id = succ->train_id;
            root->num_seats = succ->num_seats;
            root->seat_numbers = succ->seat_numbers;

            succ->pnr = tmp_pnr;
            succ->passenger_name = tmp_name;
            succ->train_id = tmp_train;
            succ->num_seats = tmp_num;
            succ->seat_numbers = tmp_seats;

            /* delete successor from right subtree */
            root->right = delete_node(root->right, succ->pnr, out_deleted);
        }
    }
    return root;
}

int bookingtree_delete(BookingTree *tree, PNR_t pnr, Booking **out_deleted) {
    if (!tree) return -1;
    *out_deleted = NULL;
    tree->root = delete_node(tree->root, pnr, out_deleted);
    if (*out_deleted) {
        tree->count--;
        return 0;
    }
    return -1;
}

static void inorder_print_rec(const Booking *node) {
    if (!node) return;
    inorder_print_rec(node->left);
    printf("PNR: %llu | Train: %d | Name: %s | Seats: %d | SeatNos: ",
           (unsigned long long)node->pnr, node->train_id,
           node->passenger_name ? node->passenger_name : "(null)", node->num_seats);
    for (int i = 0; i < node->num_seats; ++i) {
        printf("%d", node->seat_numbers ? node->seat_numbers[i] : -1);
        if (i + 1 < node->num_seats) printf(",");
    }
    printf("\n");
    inorder_print_rec(node->right);
}

void bookingtree_inorder_print(const BookingTree *tree) {
    if (!tree) return;
    inorder_print_rec(tree->root);
}

/* Free nodes (postorder) */
static void destroy_rec(Booking *node) {
    if (!node) return;
    destroy_rec(node->left);
    destroy_rec(node->right);
    if (node->passenger_name) free(node->passenger_name);
    if (node->seat_numbers) free(node->seat_numbers);
    free(node);
}

void bookingtree_destroy(BookingTree *tree) {
    if (!tree) return;
    destroy_rec(tree->root);
    tree->root = NULL;
    tree->count = 0;
}
