#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX 100

int find_city(char **row, int n, const char *name) {
    for (int i = 0; i < n; i++) {
        if (strcmp(row[i], name) == 0) {
            return i;
        }
    }
    return -1;
}


void print_connections(char **row, int **column, int n) {
    printf("1. Connections: ");
    for (int i = 0; i < n; i++) {
        printf("%s:", row[i]);
        int has_roads = 0;
        for (int j = 0; j < n; j++) {
            if (column[i][j] > 0) {
                printf(" %s (%d km)", row[j], column[i][j]);
                has_roads = 1;
            }
        }
        if (!has_roads) {
            printf(" none");
        }
        printf("\n");
    }
}


void directly_connected(char **row, int **column, int n, const char *c1, const char *c2) {
    printf("2. Directly Connected? (%s <-> %s) ", c1, c2);
    int i = find_city(row, n, c1);
    int j = find_city(row, n, c2);

    if (i == -1 || j == -1) {
        printf("Error: One or both city names do not belong to any city in the network.\n");
        return;
    }

    if (column[i][j] > 0) {
        printf("%s and %s are directly connected (length: %d km).\n", c1, c2, column[i][j]);
    } else {
        printf("%s and %s are NOT directly connected.\n", c1, c2);
    }
}


void analyze_degrees(char **row, int **column, int n) {
    printf("3. City Degrees: ");
    int max_deg = -1;
    int max_idx = 0;

    for (int i = 0; i < n; i++) {
        int deg = 0;
        for (int j = 0; j < n; j++) {
            if (column[i][j] > 0) deg++;
        }
        printf("%s: degree %d\n", row[i], deg);
        if (deg > max_deg) {
            max_deg = deg;
            max_idx = i;
        }
    }

    if (n > 0) {
        printf("City with the largest number of roads: %s (%d roads)\n", row[max_idx], max_deg);
    }

    printf("Cities with no roads at all:");
    int any_isolated = 0;
    for (int i = 0; i < n; i++) {
        int deg = 0;
        for (int j = 0; j < n; j++) {
            if (column[i][j] > 0) deg++;
        }
        if (deg == 0) {
            printf(" %s", row[i]);
            any_isolated = 1;
        }
    }
    if (!any_isolated) printf(" none");
    printf("\n");
}


void analyze_density(int **column, int n) {
    printf("4. Network Density: ");
    int roads = 0;
    
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (column[i][j] > 0) roads++;
        }
    }

    int max_roads = n * (n - 1) / 2;
    printf("Number of roads: %d (Complete graph would have: %d)\n", roads, max_roads);
    // ai
    if (roads == max_roads) {
        printf("The network is COMPLETE (and dense).\n");
    } else if (max_roads > 0 && (double)roads / max_roads >= 0.5) {
        printf("The network is NOT complete, and it is DENSE.\n");
    } else {
        printf("The network is NOT complete, and it is SPARSE.\n");
    }
    // end of ai
}


void find_extreme_roads(char **row, int **column, int n) {
    printf("5. Shortest and Longest Roads: ");
    int min_len = INT_MAX, max_len = -1;
    int min_u = -1, min_v = -1, max_u = -1, max_v = -1;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (column[i][j] > 0) {
                if (column[i][j] < min_len) {
                    min_len = column[i][j];
                    min_u = i;
                    min_v = j;
                }
                if (column[i][j] > max_len) {
                    max_len = column[i][j];
                    max_u = i;
                    max_v = j;
                }
            }
        }
    }

    if (min_u != -1) {
        printf("Shortest road: %s <-> %s (%d km)\n", row[min_u], row[min_v], min_len);
        printf("Longest road:  %s <-> %s (%d km)\n", row[max_u], row[max_v], max_len);
    } else {
        printf("No roads exist in the network.\n");
    }
}

// 6. Find all 1-stop intermediate journeys between two non-directly-connected cities
void find_one_stop_journeys(char **row, int **column, int n, const char *c1, const char *c2) {
    printf("6. One-Stop Journeys (%s -> ? -> %s) ", c1, c2);
    int u = find_city(row, n, c1);
    int v = find_city(row, n, c2);

    if (u == -1 || v == -1) {
        printf("Error: One or both cities do not exist.\n");
        return;
    }
    if (column[u][v] > 0) {
        printf("%s and %s are already directly connected.\n", c1, c2);
        return;
    }

    int shortest_total = INT_MAX;
    int best_mid = -1;

    for (int mid = 0; mid < n; mid++) {
        if (column[u][mid] > 0 && column[mid][v] > 0) {
            int total = column[u][mid] + column[mid][v];
            printf("Via %s: %d + %d = %d km\n", row[mid], column[u][mid], column[mid][v], total);
            if (total < shortest_total) {
                shortest_total = total;
                best_mid = mid;
            }
        }
    }

    if (best_mid != -1) {
        printf("Shortest 1-stop journey is via %s (%d km).\n", row[best_mid], shortest_total);
    } else {
        printf("No 1-stop journey exists between %s and %s.\n", c1, c2);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    int n;
    if (fscanf(file, "%d", &n) != 1 || n <= 0) {
        printf("Invalid number of cities.\n");
        fclose(file);
        return 1;
    }

    // making matrix where if column[i][j] > 0 means there is a road  
    char **row = malloc(n * sizeof(char *));
    int **column = malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        row[i] = malloc(MAX * sizeof(char));
        column[i] = calloc(n, sizeof(int)); 
        fscanf(file, "%99s", row[i]);
    }

    // Read roads until EOF    ||||| this section is from ai
    char from[MAX];
    char to[MAX];
    int distance;
    while (fscanf(file, "%99s %99s %d", from, to, &distance) == 3) {
        int u = find_city(row, n, from);
        int v = find_city(row, n, to);
        if (u != -1 && v != -1 && u != v) {
            column[u][v] = distance;
            column[v][u] = distance;
        }
    }
    fclose(file);

    // Run all required operations
    print_connections(row, column, n);
    if (n >= 2) {
        directly_connected(row, column, n, row[0], row[1]);
        directly_connected(row, column, n, row[0], "UnknownCity");
    }
    analyze_degrees(row, column, n);
    analyze_density(column, n);
    find_extreme_roads(row, column, n);
    if (n >= 3) {
        find_one_stop_journeys(row, column, n, row[0], row[n - 1]);
    }

    // Free all dynamically allocated memory
    for (int i = 0; i < n; i++) {
        free(row[i]);
        free(column[i]);
    }
    free(row);
    free(column);

    return 0;
}