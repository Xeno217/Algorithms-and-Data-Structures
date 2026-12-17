#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int quantity;
} Item;
typedef struct {
    char name[50];
    int appeal;
    int required;
    int value;
    Item items[10]; 
} Receipt;
void findmax(Receipt *receipts, int T, Item *items, int N);
int compareReceiptsDesc(const void *a, const void *b);
double getScore(const Receipt *r) {
    if (r->value > 0) {
        return (double)r->appeal / r->value;
    } else {
        return 0.0;
    }
}
void printSortedReceipts(const Receipt *receipts, int T) {
    if (T <= 0) {
        return;
    }

    // Create a new array so the original receipts array stays untouched
    Receipt *sorted = malloc((size_t)T * sizeof(Receipt));
    if (sorted == NULL) {
        perror("malloc failed");
        return;
    }

    // Copy each receipt and add up its total item quantity into value
    for (int i = 0; i < T; i++) {
        sorted[i] = receipts[i];

        int limit = sorted[i].required;
        if (limit > 10) {
            limit = 10;
        }

        int total_qty = 0;
        for (int j = 0; j < limit; j++) {
            total_qty = total_qty + sorted[i].items[j].quantity;
        }
        sorted[i].value = total_qty;
    }

    // Sort the new array from highest score to lowest score
    qsort(sorted, (size_t)T, sizeof(Receipt), compareReceiptsDesc);

    // Print the sorted array
    printf("Receipts sorted in decreasing order:\n");
    for (int i = 0; i < T; i++) {
        double score = getScore(&sorted[i]);
        printf("%d. %s | appeal=%d | total_qty=%d | ratio=%.2f\n",
               i + 1,
               sorted[i].name,
               sorted[i].appeal,
               sorted[i].value,
               score);
    }

    free(sorted);
}
int compareReceiptsDesc(const void *a, const void *b) {
    const Receipt *r1 = (const Receipt *)a;
    const Receipt *r2 = (const Receipt *)b;

    double s1 = getScore(r1);
    double s2 = getScore(r2);

    if (s1 > s2) {
        return -1; // r1 has a higher score, so put r1 first
    } else if (s1 < s2) {
        return 1;  // r2 has a higher score, so put r2 first
    } else {
        return 0;  // both have the same score
    }
}
int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage: %s <filename> <receipts_filename>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (f == NULL)
    {
        perror("Error opening file");
        return 1;
    }

    FILE *f2 = fopen(argv[2], "r");
    if (f2 == NULL)
    {
        perror("Error opening file");
        return 1;
    }

    int N;
    int T;
    Item *items;
    fscanf(f, "%d", &N);
    items = malloc(N * sizeof(Item));
    for (int i = 0; i < N; i++)
    {
        fscanf(f, "%s %d", items[i].name, &items[i].quantity);
    }
    fscanf(f2, "%d", &T);
    Receipt *receipts = malloc(T * sizeof(Receipt));
    for (int i = 0; i < T; i++) {
        if (fscanf(f2, "%49s %d %d",
                   receipts[i].name,
                   &receipts[i].appeal,
                   &receipts[i].required) != 3) {
            printf("Failed to read receipt %d header\n", i);
            break;
            
        }

        int count = receipts[i].required;
        if (count > 10) {
            printf("Warning: %s has %d items, capping at 10\n", receipts[i].name, count);
            count = 10;
        }

        for (int j = 0; j < count; j++) {
            if (fscanf(f2, "%49s %d",
               receipts[i].items[j].name,
               &receipts[i].items[j].quantity) != 2) {
        printf("Failed reading item %d of receipt %s\n", j, receipts[i].name);
        return 1;
            }
        
        }

        // If the file has more than 10 items on a receipt, consume the extras so alignment stays intact
        for (int j = count; j < receipts[i].required; j++) {
            char extra_name[50];
            int extra_qty;
            fscanf(f2, "%49s %d", extra_name, &extra_qty);
        }


    }
    findmax(receipts, T, items, N);
    
    fclose(f);
    fclose(f2);
    return 0;
}
void findmax(Receipt *receipts, int T, Item *items, int N) {
    if (T <= 0) {
        return;
    }
    for (int i = 0; i < T; i++) {
        int limit = receipts[i].required < 10 ? receipts[i].required : 10;
        int total_qty = 0;
        for (int j = 0; j < limit; j++) {
            total_qty = total_qty + receipts[i].items[j].quantity;
        }
        receipts[i].value = total_qty;
    }
    Receipt *sorted = malloc((size_t)T * sizeof(Receipt));
    if (sorted == NULL) {
        perror("malloc failed");
        return;
    }
    for (int i = 0; i < T; i++) {
        sorted[i] = receipts[i];
    }
    qsort(sorted, (size_t)T, sizeof(Receipt), compareReceiptsDesc);

    for (int i = 0; i < T; i++) {
        int limit = sorted[i].required < 10 ? sorted[i].required : 10;
        int max_batches = -1;
        int can_fulfill = 1;

        for (int j = 0; j < limit; j++) {
            int req_qty = sorted[i].items[j].quantity;
            if (req_qty <= 0) {
                can not f
                can_fulfill = 0;
                max_batches = 0;
                break;
            }

            int found = 0;
            int possible_batches = 0;
            for (int k = 0; k < N; k++) {
                if (strcmp(sorted[i].items[j].name, items[k].name) == 0) {
                    found = 1;
                    possible_batches = items[k].quantity / req_qty;
                    break;
                }
            }

            if (!found || possible_batches <= 0) {
                can_fulfill = 0;
                max_batches = 0;
                break;
            }

            if (max_batches == -1 || possible_batches < max_batches) {
                max_batches = possible_batches;
            }
        }

        if (can_fulfill && max_batches > 0) {
            for (int j = 0; j < limit; j++) {
                int req_qty = sorted[i].items[j].quantity;
                for (int k = 0; k < N; k++) {
                    if (strcmp(sorted[i].items[j].name, items[k].name) == 0) {
                        items[k].quantity -= max_batches * req_qty;
                        break;
                    }
                }
            }
            printf("The receipt %s has been fulfilled %d times (appeal=%d, ratio=%.2f).\n",
                   sorted[i].name, max_batches, sorted[i].appeal, getScore(&sorted[i]));
        } else {
            printf("The receipt %s cannot be fulfilled.\n", sorted[i].name);
        }
    }

    free(sorted);
}