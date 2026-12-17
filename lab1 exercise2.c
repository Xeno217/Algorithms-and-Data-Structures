#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[31];          
    int mark;
    struct Student *next;
};
void numberStudents(struct Student *head) {
    int count = 0;
    struct Student *current = head;
    while (current != NULL) {
        current->id = count++;
        current = current->next;
    }
}
void averageMark(struct Student *head) {
    int sum = 0;
    int count = 0;
    struct Student *current = head;
    while (current != NULL) {
        sum += current->mark;
        count++;
        current = current->next;
    }
    if (count > 0) {
        double average = (double)sum / count;
        printf("Average mark: %.2f\n", average);
    } else {
        printf("No students in the list.\n");
    }
}
void highestMark(struct Student *head) {
    if (head == NULL) {
        printf("No students in the list.\n");
        return;
    }

    struct Student *current = head;
    struct Student *highest = head;

    while (current != NULL) {
        if (current->mark > highest->mark) {
            highest = current;
        }
        current = current->next;
    }

    printf("Highest mark: %d, Student: %s\n", highest->mark, highest->name);
}
void lowestMark(struct Student *head) {
    if (head == NULL) {
        printf("No students in the list.\n");
        return;
    }

    struct Student *current = head;
    struct Student *lowest = head;

    while (current != NULL) {
        if (current->mark < lowest->mark) {
            lowest = current;
        }
        current = current->next;
    }

    printf("Lowest mark: %d, Student: %s\n", lowest->mark, lowest->name);
}
void removestudent(Student **head, const char *name) {
    Student *current = *head;
    Student *prev = NULL;

    while (current != NULL && strcmp(current->name, name) != 0) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        return;
    }

    if (prev == NULL) {
        *head = current->next;
    } else {
        prev->next = current->next;
    }

    free(current);
} 
void addStudent(Student **head, const char *name, int mark) {
    Student *current = *head;
    Student *prev = NULL;
    
    while (current != NULL && strcmp(current->name, name) < 0) {
        prev = current;
        current = current->next;
    }

    if (current != NULL && strcmp(current->name, name) == 0) {
        current->mark = mark;
        return;
    }

    Student *newNode = malloc(sizeof(Student));
    if (newNode == NULL) {
        perror("Failed to allocate memory");
        exit(1);
    }
    strcpy(newNode->name, name);
    newNode->mark = mark;

    
    if (prev == NULL) {
        
        newNode->next = *head;
        *head = newNode;
    } else {
        
        newNode->next = current;
        prev->next = newNode;
    }
}
void sortByMark(struct Student **head) {
    if (*head == NULL || (*head)->next == NULL) {
        return;
    }

    struct Student *sorted = NULL;

    while (*head != NULL) {
        struct Student *current = *head;
        *head = (*head)->next;

        if (sorted == NULL || current->mark < sorted->mark) {
            current->next = sorted;
            sorted = current;
        } else {
            struct Student *temp = sorted;
            while (temp->next != NULL && temp->next->mark <= current->mark) {
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
    }

    *head = sorted;
}
int main() {
    FILE *file = fopen("marks.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    struct Student *head = NULL;
    char tempName[31];
    int tempMark;

    while (fscanf(file, "%30s %d", tempName, &tempMark) == 2) {
        addStudent(&head, tempName, tempMark);
    }
    fclose(file);

    int count = numberStudents(head);

    FILE *saveto = fopen("newlist.txt", "w");
    if (saveto == NULL) {
        printf("Error opening output file.\n");
        return 1;
    }
    struct Student *current = head;
    while (current != NULL) {
        fprintf(saveto, "%s %d\n", current->name, current->mark);
        current = current->next;
    }
    fclose(saveto);

    
    printf("Total students: %d\n", count);
    averageMark(head);
    highestMark(head);
    lowestMark(head);

    
    sortByMark(&head);

    FILE *savebymark = fopen("savebymark.txt", "w");
    if (savebymark == NULL) {
        printf("Error opening output file.\n");
        return 1;
    }
    current = head;
    while (current != NULL) {
        fprintf(savebymark, "%s %d\n", current->name, current->mark);
        current = current->next;
    }
    fclose(savebymark);

    
    while (head != NULL) {
        struct Student *temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
