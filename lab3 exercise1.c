#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define N 30

int readFile(char *file_name, int **arr);
int bin_search(int *v, int l, int r, int key, int *calls_count){
    (*calls_count)++;
    if(l>r) return -1;
    int mid=l+(r-l)/2;
    if(v[mid]==key){
        int early_occ=bin_search(v, l, mid-1, key, calls_count);
        if(early_occ!=-1) return early_occ;
        return mid;
    }
    if(v[mid]<key) return bin_search(v, mid+1, r, key, calls_count);
    else return bin_search(v, l, mid-1, key, calls_count);
}
int bin_search_iter(int *v, int l, int r, int key){
    int ans=-1;
    while(l<=r){
        int mid=l+(r-l)/2;
        if(v[mid]==key){
            ans=mid;
            r=mid-1;
        }
        else if(v[mid]>key) r=mid-1;
        else l=mid+1;
    }
    return ans;
}

int main(int argc, char **argv){
    int *arr, count=readFile(argv[argc-1], &arr);
    if(count==-1){
        printf("wrong file name.\n");
        return 0;
    }
    int input;
    int search; 
    int calls=0;
    int light=1;
    while(light==1){
        printf("Please enter the number you want to search:\n");scanf("%d", &input);
        if(input<0) light=0;
        else{
            search=bin_search(arr, 0, count-1, input, &calls);
            if(search==-1) printf("-1\n");
            else{
                printf("The number you entered is at index %d.\n", search);

                int check_result=bin_search_iter(arr, 0, count-1, input);
                printf("The results of the iterative binary search: %d\n", check_result);

                printf("The algorithm used %d calls to find the result and log2N is %.2f\n", calls, log2(count));
            }
        }
    }
    free(arr);
    printf("Bye.\n");
return 0;
}

int readFile(char *file_name, int **arr){
    FILE *file=fopen(file_name, "r");
    char input[N]; int count;
    while(file==NULL){
        printf("File not found please enter a valid file name or type 'stop' to terminate:\n");
        scanf("%s", input);
        if(strcmp(input, "stop")==0) return -1;
        else file=fopen(input, "r");
    }
    fscanf(file, "%d", &count);
    *arr=(int *)malloc(count*sizeof(int));
    for(int i=0;i<count;i++){
        fscanf(file, "%d", &(*arr)[i]);
    }
    fclose(file);
    return count;
}

