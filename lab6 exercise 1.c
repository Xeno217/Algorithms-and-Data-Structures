#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    struct bss {
        char *nm;
        int x, y;
    };
    FILE *f = fopen("bss.txt", "r");
    if (f == NULL) return 1;
    struct bss *bs = malloc(sizeof(struct bss));
    for (int i = 1; i <= fscanf(f, "%ms %d %d", &bs->nm, &bs->x, &bs->y); i++,bs=realloc((i+1)*sizeof(struct bss)));
    



    fclose(f);
    free(bs->nm);
    free(bs);
    return 0;
}