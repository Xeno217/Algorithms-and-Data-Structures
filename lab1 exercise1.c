#include <stdio.h>
#include <stdlib.h>

struct Node {
    int id;
    int lives;
    struct Node *left;
    struct Node *right;
};


struct Node* createCircle(int N, int L) {
    struct Node *head = NULL;
    struct Node *curr = NULL;

    for (int i = 1; i <= N; i++) {
        struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
        newNode->id = i;
        newNode->lives = L;

        if (head == NULL) {
            head = newNode;
            head->right = head;
            head->left = head;
            curr = head;
        } else {
            
            newNode->right = head;
            newNode->left = curr;
            curr->right = newNode;
            head->left = newNode;
            curr = newNode;
        }
    }
    return head;
}


void circle_remover(int N, int M, int L, int K) {
    struct Node *curr = createCircle(N, L);
    struct Node *elimHead = NULL; 
    int remaining = N;

    while (remaining > K){

        for (int i = 0; i < M - 1; i++) {
            curr = curr->right;
        }
        if (curr->lives > 0) {
            curr->lives --;
            curr = curr->right;
        } 
        else {
            struct Node *removed = curr;
            struct Node *nextNode = curr->right;

            removed->left->right = removed->right;
            removed->right->left = removed->left;
            remaining = remaining - 1;

            removed->right = NULL;
            removed->left = NULL;
            if (elimHead == NULL) {
                elimHead = removed;
            } else {
                struct Node *temp = elimHead;
                while (temp->right != NULL) {
                    temp = temp->right;
                }
                temp->right = removed;
            }

            curr = nextNode;
        }
    }

    
    printf("Eliminated: ");
    struct Node *temp = elimHead;
    while (temp != NULL) {
        printf("%d ", temp->id);
        struct Node *toFree = temp;
        temp = temp->right;
        free(toFree);
    }

    
    printf("\nSurvived: ");
    for (int i = 0; i < remaining; i++) {
        printf("%d ", curr->id);
        struct Node *toFree = curr;
        curr = curr->right;
        free(toFree);
    }
    printf("\n");
}

int main() {
    int N, M, L, K;
    

    printf("Enter N (objects), M (step), L (lives), K (survivors): ");
    scanf("%d %d %d %d", &N, &M, &L, &K);

    circle_remover(N, M, L, K);

    return 0;
}