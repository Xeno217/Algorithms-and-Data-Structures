#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int coins[100]; 
void findMinCoins(int amount, int n, int *coins) {
    
    
    for (int i = n - 1; i >= 0; i--) {
        
        while (amount >= coins[i]) {
            amount -= coins[i];
            printf("%d", coins[i]);
        }
    }
    printf("\n");
}
int main(int argc, char *argv[])
{
    if (argc < 3) {
        printf("Usage: %s <filename> <amount>\n", argv[0]);
        return 1;
    }
    
    printf("Filename: %s\n", argv[1]);
    FILE *f = fopen(argv[1], "r");



    int b= atoi(argv[2]);
    printf("Amount: %d\n", b);
    int a;
    fscanf(f, "%d", &a);
    printf("Number of coins: %d\n", a);
    for (int i = 0; i < a; i++) {
        fscanf(f, "%d", &coins[i]);
        printf("%d ", coins[i]);
    }

    fclose(f);
    findMinCoins(b, a, coins);
    return 0;
}



