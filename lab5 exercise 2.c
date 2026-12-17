#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[50];
    int pleasure;
    int start;
    int end;
    int value;
} Program;

static int g_mode = 1;

int comparePrograms(const void *a, const void *b);
void findmax(Program *programs, int n, int mode);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <filename> <amount>\n", argv[0]);
        return 1;
    }

    int fahh = atoi(argv[2]);
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    int number = 0;
    if (fscanf(file, "%d", &number) != 1 || number <= 0) {
        printf("Invalid number read from file.\n");
        fclose(file);
        return 1;
    }
    printf("The number read from the file is: %d\n", number);

    Program *programs = malloc((size_t)number * sizeof(Program));
    if (programs == NULL) {
        perror("Memory allocation failed");
        fclose(file);
        return 1;
    }

    for (int i = 0; i < number; i++) {
        if (fscanf(file, "%49s %d %d %d",
                   programs[i].name,
                   &programs[i].pleasure,
                   &programs[i].start,
                   &programs[i].end) != 4) {
            printf("Error reading program %d.\n", i);
            free(programs);
            fclose(file);
            return 1;
        }

        if (fahh == 1) {
            programs[i].value = 1; // 1 count per selected program
        } else if (fahh == 2) {
            programs[i].value = programs[i].pleasure * (programs[i].end - programs[i].start + 1);
        } else {
            programs[i].value = 0;
        }
    }

    findmax(programs, number, fahh);

    free(programs);
    fclose(file);
    return 0;
}

int comparePrograms(const void *a, const void *b) {
    const Program *p1 = (const Program *)a;
    const Program *p2 = (const Program *)b;

    if (g_mode == 1) {
        // Earliest end time first (classic interval scheduling)
        if (p1->end != p2->end) return (p1->end < p2->end) ? -1 : 1;
        if (p1->start != p2->start) return (p1->start < p2->start) ? -1 : 1;
        return 0;
    }

    // Mode 2 (and fallback): higher value comes first
    if (p1->value > p2->value) return -1;
    if (p1->value < p2->value) return 1;
    return 0;
}

void findmax(Program *programs, int n, int mode) {
    g_mode = mode;
    qsort(programs, (size_t)n, sizeof(Program), comparePrograms);

    Program *selected = malloc((size_t)n * sizeof(Program));
    if (selected == NULL) {
        perror("Memory allocation failed");
        return;
    }

    int selected_count = 0;
    int total_value = 0;

    for (int i = 0; i < n; i++) {
        int overlaps = 0;
        for (int j = 0; j < selected_count; j++) {
            // Use <= instead of < if back-to-back times like [1, 5] and [5, 8] overlap
            if (programs[i].start < selected[j].end &&
                selected[j].start < programs[i].end) {
                overlaps = 1;
                break;
            }
        }

        if (!overlaps) {
            selected[selected_count++] = programs[i];
            total_value += programs[i].value;
            printf("Selected: %s | Pleasure: %d | Start: %d | End: %d | Value: %d\n",
                   programs[i].name,
                   programs[i].pleasure,
                   programs[i].start,
                   programs[i].end,
                   programs[i].value);
        }
    }

    printf("\nSelected programs: %d | Total value: %d\n", selected_count, total_value);
    free(selected);
}  