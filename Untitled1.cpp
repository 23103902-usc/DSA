#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define LENGTH 32  // initial number of bits

typedef struct {
    unsigned int *array; // dynamic array of bit blocks
    int max;             // maximum number of bits
    int count;           // number of 1s stored
} List;

// Helper: get index and mask for a position
static inline void getIndexMask(int position, int *idx, unsigned int *mask) {
    *idx  = position / (sizeof(unsigned int) * 8);
    *mask = 1u << (position % (sizeof(unsigned int) * 8));
}

// Initialize
void initialize(List *L) {
    int blocks = (LENGTH + 31) / 32;
    L->array = (unsigned int *)calloc(blocks, sizeof(unsigned int));
    L->max = LENGTH;
    L->count = 0;
}

// Resize (double the capacity)
void resize(List *L) {
    int oldBlocks = (L->max + 31) / 32;
    L->max *= 2;
    int newBlocks = (L->max + 31) / 32;
    L->array = (unsigned int *)realloc(L->array, newBlocks * sizeof(unsigned int));
    for (int i = oldBlocks; i < newBlocks; i++) {
        L->array[i] = 0; // clear new memory
    }
}

// Insert at position
void insertPos(List *L, int position, int data) {
    if (position < 0 || position > L->max) {
        printf("Invalid position!\n");
        return;
    }
    if (position >= L->max) resize(L);

    int idx; unsigned int mask;
    getIndexMask(position, &idx, &mask);

    if (data) {
        if (!(L->array[idx] & mask)) L->count++;
        L->array[idx] |= mask;  // set bit
    } else {
        if (L->array[idx] & mask) L->count--;
        L->array[idx] &= ~mask; // clear bit
    }
}

// Delete at position
void deletePos(List *L, int position) {
    if (position < 0 || position >= L->max) {
        printf("Invalid position!\n");
        return;
    }
    int idx; unsigned int mask;
    getIndexMask(position, &idx, &mask);

    if (L->array[idx] & mask) {
        L->array[idx] &= ~mask;
        L->count--;
    }
}

// Locate: find the first position with `data = 1`
int locate(List *L, int data) {
    for (int pos = 0; pos < L->max; pos++) {
        int idx; unsigned int mask;
        getIndexMask(pos, &idx, &mask);
        if (((L->array[idx] & mask) != 0) == data)
            return pos;
    }
    return -1;
}

// Retrieve: check bit at position
int retrieve(List *L, int position) {
    if (position < 0 || position >= L->max) {
        printf("Invalid position!\n");
        return -1;
    }
    int idx; unsigned int mask;
    getIndexMask(position, &idx, &mask);
    return (L->array[idx] & mask) != 0;
}

// Insert in sorted order (lowest free bit after last set one)
void insertSorted(List *L, int data) {
    if (L->count >= L->max) resize(L);

    for (int pos = 0; pos < L->max; pos++) {
        if (!retrieve(L, pos)) {
            insertPos(L, pos, data);
            return;
        }
    }
}

// Display all bits
void display(List *L) {
    printf("{");
    bool first = true;
    for (int pos = 0; pos < L->max; pos++) {
        if (retrieve(L, pos)) {
            if (!first) printf(", ");
            printf("%d", pos);
            first = false;
        }
    }
    printf("}\n");
}

// Free memory
void makeNULL(List *L) {
    free(L->array);
    L->array = NULL;
    L->max = 0;
    L->count = 0;
}

// Demo
int main() {
    List L;
    initialize(&L);

    insertPos(&L, 0, 1);
    insertPos(&L, 4, 1);
    insertPos(&L, 5, 1);
    printf("List: "); display(&L); // {0, 4, 5}

    deletePos(&L, 4);
    printf("After delete: "); display(&L); // {0, 5}

    printf("Locate first 1: %d\n", locate(&L, 1));
    printf("Retrieve position 5: %d\n", retrieve(&L, 5));

    makeNULL(&L);
    return 0;
}

