// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// void print_flights(char **airports, int **index, int n) {
//     printf("1. flights;\n");
//     for (int i = 0; i < n; i++) {
//         printf("%s:", airports[i]);
//         int has_flights = 0;
//         for (int j = 0; j < n; j++) {
//             if (index[i][j] > 0) {
//                 printf(" %s (%d km)", airports[j], index[i][j]);
//                 has_flights = 1;
//             }
//         }
//         if (!has_flights) {
//             printf(" none");
//         }
//         printf("\n");
//     }
// }
// void direct_flight(char **airports, int **index, int n, const char *from, const char *to) {
//     printf("2. Direct Flight? (%s -> %s) ", from, to);
//     int u = -1, v = -1;
//     for (int i = 0; i < n; i++) {
//         if (strcmp(airports[i], from) == 0) u = i;
//         if (strcmp(airports[i], to) == 0) v = i;
//     }
//     if (u == -1 || v == -1) {
//         printf("Error: One or both airport names do not belong to any airport in the network.\n");
//         return;
//     }
//     if (index[u][v] > 0) {
//         printf("Direct flight exists (%d km).\n", index[u][v]);
//         if (index[v][u] > 0) {
//             printf("Return flight exists (%d km).\n", index[v][u]);
//             if (index[u][v] == index[v][u]) {
//                 printf("The flights are of equal price.\n");
//             } else {
//                 printf("The flights are of different prices.\n");
//             }
//         } else {
//             printf("No return flight exists.\n");
//         }
        
//     } else {
//         printf("No direct flight exists.\n");
//     }

// }
// void depart_and_arrive(char **airports, int **index, int n) {
//     printf("3. Departing and arriving flights\n");
//     int u = -1, v = -1;
//     for (int i = 0; i < n; i++) {
//         if (strcmp(airports[i], from) == 0) u = i;
//         if (strcmp(airports[i], to) == 0) v = i;
//     }
//     if (u == -1 || v == -1) {void depart_and_arrive(char **airports, int **index, int n) {
//     printf("3. Departing and arriving flights\n");
//     for (int i = 0; i < n; i++) {
//         int departing = 0;
//         int arriving = 0;
//         for (int j = 0; j < n; j++) {
//             if (index[i][j] > 0) departing++; 
//             if (index[j][i] > 0) arriving++;  
//         }
//         printf("%s: %d departing, %d arriving\n", airports[i], departing, arriving);
//         if (departing == 0) {
//             printf("  No departing flights from %s.\n", airports[i]);
//         }
//         if (arriving == 0) {
//             printf("  No arriving flights to %s.\n", airports[i]);
//         }
//     }
// }
// void affordable_flights(char **airports, int **index, int n, int budget) {
//     printf("4. Affordable Flights (budget: %d)\n", budget);
//     int found = 0;
//     for (int i = 0; i < n; i++) {
//         for (int j = 0; j < n; j++) {
//             if (index[i][j] > 0 && index[i][j] <= budget) {
//                 printf("%s -> %s (%d km)\n", airports[i], airports[j], index[i][j]);
//                 found = 1;
//             }
//         }
//     }
//     if (!found) {
//         printf("No flights are affordable within the budget.\n");
//     }
// }

// int main(int argc, char *argv[]) {
//     if (argc != 2) {
//         printf("Usage: %s <filename>\n", argv[0]);
//         return 1;
//     }

//     FILE *file = fopen(argv[1], "r");
//     if (file == NULL) {
//         printf("Error opening file!\n");
//         return 1;
//     }

//     int n;
//     if (fscanf(file, "%d", &n) != 1 || n <= 0) {
//         printf("Invalid number of cities.\n");
//         fclose(file);
//         return 1;
//     }

    
//     char **airports = malloc(n * sizeof(char *));
//     int **index = malloc(n * sizeof(int *));
//     for (int i = 0; i < n; i++) {
//         airports[i] = malloc(100 * sizeof(char));
//         index[i] = calloc(n, sizeof(int)); 
//         fscanf(file, "%99s", airports[i]);
//     }

    
//     char from[100];
//     char to[100];
//     int price;
//     while (fscanf(file, "%99s %99s %d", from, to, &price) == 3) {
//         int u = -1, v = -1;
//         for (int i = 0; i < n; i++) {
//             if (strcmp(airports[i], from) == 0) u = i;
//             if (strcmp(airports[i], to) == 0) v = i;
//         }
//         if (u != -1 && v != -1 && u != v) {
//             index[u][v] = price;
//         }
//     }
//     fclose(file);

//     print_flights(airports, index, n);
//     if (n >= 2) {
//         direct_flight(airports, index, n, airports[0], airports[1]);
//     }
//     depart_and_arrive(airports, index, n);
//     scanf("budget: %d", &price);
//     affordable_flights(airports, index, n, price);

// }
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Flight{
    int dest;
    int price;
    struct Flight *next;
} Flight;

void add_flight(Flight **adj, int u, int v, int price) {
    Flight *new_node = malloc(sizeof(Flight));
    new_node->dest = v;
    new_node->price = price;
    new_node->next = adj[u];
    adj[u] = new_node;
}


void print_flights(char **airports, Flight **adj, int n) {
    printf("1. Flights:\n");
    for (int i = 0; i < n; i++) {
        printf("%s:", airports[i]);
        Flight *current = adj[i];
        if (current == NULL) {
            printf(" none");
        }
        while (current != NULL) {
            printf(" %s ($%d)", airports[current->dest], current->price);
            current = current->next;
        }
        printf("\n");
    }
}

void direct_flight(char **airports, Flight **adj, int n, const char *from, const char *to) {
    printf("\n2. Direct Flight? (%s -> %s)\n", from, to);
    int u = -1, v = -1;
    for (int i = 0; i < n; i++) {
        if (strcmp(airports[i], from) == 0) u = i;
        if (strcmp(airports[i], to) == 0) v = i;
    }
    if (u == -1 || v == -1) {
        printf("Error: One or both airport names do not belong to any airport in the network.\n");
        return;
    }

    int price_uv = -1, price_vu = -1;

     
    for (Flight *current = adj[u]; current != NULL; current = current->next) {
        if (current->dest == v) {
            price_uv = current->price;
            break;
        }
    }

    
    for (Flight *current = adj[v]; current != NULL; current = current->next) {
        if (current->dest == u) {
            price_vu = current->price;
            break;
        }
    }

    if (price_uv != -1) {
        printf("Direct flight exists ($%d).\n", price_uv);
    } else {
        printf("No direct flight exists.\n");
    }

    if (price_vu != -1) {
        printf("Return flight exists ($%d).\n", price_vu);
        if (price_uv != -1) {
            if (price_uv == price_vu) {
                printf("The flights are of equal price.\n");
            } else {
                printf("The flights are of different prices.\n");
            }
        }
    } else {
        printf("No return flight exists.\n");
    }
}

void depart_and_arrive(char **airports, Flight **adj, int n) {
    printf("\n3 & 4. Departing and arriving flights:\n");
    for (int i = 0; i < n; i++) {
        
        int departing = 0;
        for (Flight *current = adj[i]; current != NULL; current = current->next) {
            departing++;
        }

        
        int arriving = 0;
        for (int j = 0; j < n; j++) {
            for (Flight *current = adj[j]; current != NULL; current = current->next) {
                if (current->dest == i) {
                    arriving++;
                }
            }
        }

        printf("%s: %d departing, %d arriving\n", airports[i], departing, arriving);
        if (departing == 0) {
            printf("  No departing flights from %s.\n", airports[i]);
        }
        if (arriving == 0) {
            printf("  No arriving flights to %s.\n", airports[i]);
        }
    }
}

void affordable_flights(char **airports, Flight **adj, int n, const char *start, int budget) {
    printf("\n5. Affordable Flights from %s (max budget: $%d):\n", start, budget);
    int u = -1;
    for (int i = 0; i < n; i++) {
        if (strcmp(airports[i], start) == 0) {
            u = i;
            break;
        }
    }
    if (u == -1) {
        printf("Error: Airport %s not found.\n", start);
        return;
    }

    int found = 0;
    for (Flight *current = adj[u]; current != NULL; current = current->next) {
        if (current->price <= budget) {
            printf("%s -> %s ($%d)\n", airports[u], airports[current->dest], current->price);
            found = 1;
        }
    }
    if (!found) {
        printf("No flights from %s are affordable within the budget.\n", start);
    }
}


void compare_memory(Flight **adj, int n) {
    printf("\n6. Flight Count & Memory Comparison:\n");
    int flights = 0;
    for (int i = 0; i < n; i++) {
        for (Flight *current = adj[i]; current != NULL; current = current->next) {
            flights++;
        }
    }

    int list_cells = n + flights * 3; 
    int matrix_cells = n * n;         

    printf("Total flights: %d\n", flights);
    printf("Adj list memory cells: %d (n=%d heads + %d flights * 3 fields)\n", list_cells, n, flights);
    printf("Adj matrix memory cells: %d (%d x %d)\n", matrix_cells, n, n);

    if (list_cells < matrix_cells) {
        printf("Adj list is favorable.\n");
    } else if (list_cells > matrix_cells) {
        printf("Adj matrix is favorable.\n");
    } else {
        printf("Both use the same number of place.\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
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
        printf("Invalid number of airports.\n");
        fclose(file);
        return 1;
    }

    char **airports = malloc(n * sizeof(char *));
    Flight **adj = calloc(n, sizeof(Flight *)); // Array of list heads initialized to NULL

    for (int i = 0; i < n; i++) {
        airports[i] = malloc(100 * sizeof(char));
        fscanf(file, "%99s", airports[i]);
    }

    char from[100];
    char to[100];
    int price;
    while (fscanf(file, "%99s %99s %d", from, to, &price) == 3) {
        int u = -1, v = -1;
        for (int i = 0; i < n; i++) {
            if (strcmp(airports[i], from) == 0) u = i;
            if (strcmp(airports[i], to) == 0) v = i;
        }
        if (u != -1 && v != -1 && u != v) {
            add_flight(adj, u, v, price);
        }
    }
    fclose(file);

    print_flights(airports, adj, n);
    if (n >= 2) {
        direct_flight(airports, adj, n, airports[0], airports[1]);
    }
    depart_and_arrive(airports, adj, n);

    char start_airport[100];
    int budget;
    printf("\nEnter departure airport and max budget: ");
    if (scanf("%99s %d", start_airport, &budget) == 2) {
        affordable_flights(airports, adj, n, start_airport, budget);
    }

    compare_memory(adj, n);

    
    for (int i = 0; i < n; i++) {
        Flight *current = adj[i];
        while (current != NULL) {
            Flight *temp = current;
            current = current->next;
            free(temp);
        }
        free(airports[i]);
    }
    free(adj);
    free(airports);

    return 0;
}