#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int combinations(int count; char *nlines; int prenum; char *preline){
    
}
int main(int argc, char *argv[]){
    if(argc!=3){
        printf("Please enter the  input and output file names.\n");
        return 0;
    }
    FILE *input=fopen(argv[1], "r");
    FILE *output=fopen(argv[2], "w");
    if(input==NULL || output==NULL){
        printf("wrong file name.\n");
        return 0;
    }
    fscanf(input, "%d", &N);
    int *nlines=(char**)malloc(N*sizeof(char*));
    int count = 1;
    for(int i=0;i<N;i++){
        nlines[i]=(char*)malloc(100*sizeof(char));
        fscanf(input, "%s", nlines[i]);
        int len = strlen(nlines[i]);
        count = count*len;
    }



    
    free(nlines);
    fclose(input);
    fclose(output);
}