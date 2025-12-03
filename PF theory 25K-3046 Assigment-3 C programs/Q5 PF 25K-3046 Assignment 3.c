#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <error.h>

#define INITIAL_CAPACITY 4
#define MAX_LINE_LENGTH 1024

void insertLine(char ***lines, int *lineCount, int *capacity, int index, const char *text) {
    if (index < 0 || index > *lineCount) {
        printf("Invalid index.\n");
        return;
    }
    if (*lineCount >= *capacity) {
        int newCapacity = (*capacity) * 2;
        char **temp = (char**)realloc(*lines, newCapacity * sizeof(char*));
        if (!temp) {
            perror("Memory allocation failed");
            exit(EXIT_FAILURE);
        }
        *lines = temp;
        *capacity = newCapacity;
    }
    if (*lineCount > index) {
        int j;
        for (j = *lineCount; j > index; j--) {
            (*lines)[j] = (*lines)[j-1];
        }
    }
    (*lines)[index] = (char*)malloc(strlen(text) + 1);
    if (!(*lines)[index]) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    strcpy((*lines)[index], text);
    (*lineCount)++;
}

void deleteLine(char ***lines, int *lineCount, int index) {
    if (index < 0 || index >= *lineCount) {
        printf("Invalid index.\n");
        return;
    }
    free((*lines)[index]);
    int j;
    for (j = index; j < *lineCount - 1; j++) {
        (*lines)[j] = (*lines)[j+1];
    }
    (*lineCount)--;
}

void printAllLines(char **lines, int lineCount) {
    int j;
    for (j = 0; j < lineCount; j++) {
        printf("%d: %s\n", j + 1, lines[j]);
    }
}
void freeAll(char **lines, int lineCount) {
    int j;
    for (j = 0; j < lineCount; j++) {
        free(lines[j]);
    }
    free(lines);
}

void shrinkToFit(char ***lines, int lineCount, int *capacity) {
    if (*capacity > lineCount) {
        char **temp = (char**)realloc(*lines, lineCount * sizeof(char*));
        if (!temp && lineCount > 0) {
            perror("Memory reallocation failed");
            exit(EXIT_FAILURE);
        }
        *lines = temp;
        *capacity = lineCount;
    }
}

void saveToFile(char **lines, int lineCount, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("Cannot open file for writing");
        return;
    }
    int j;
    for (j = 0; j < lineCount; j++) {
        fprintf(fp, "%s\n", lines[j]);
    }
    fclose(fp);
}
void loadFromFile(char ***lines, int *lineCount, int *capacity, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Cannot open file for reading");
        return;
    }
    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, MAX_LINE_LENGTH, fp)) {
        buffer[strcspn(buffer, "\n")] = '\0';
        insertLine(lines, lineCount, capacity, *lineCount, buffer);
    }
    fclose(fp);
}

int main() {
    char **lines = (char**)malloc(INITIAL_CAPACITY * sizeof(char*));
    if (!lines) {
        perror("Initial memory allocation failed");
        exit(EXIT_FAILURE);
    }
    int lineCount = 0;
    int capacity = INITIAL_CAPACITY;
    int choice;
    char input[MAX_LINE_LENGTH];
    int index;

    while (1) {
        printf("\n1. Insert Line\n2. Delete Line\n3. Print All Lines\n4. Save to File\n5. Load from File\n6. Shrink to Fit\n7. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;
        getchar();
        switch (choice) {
            case 1:
                printf("Enter index to insert: ");
                if (scanf("%d", &index) != 1) break;
                getchar();
                printf("Enter text: ");
                fgets(input, MAX_LINE_LENGTH, stdin);
                input[strcspn(input, "\n")] = '\0';
                insertLine(&lines, &lineCount, &capacity, index, input);
                break;
            case 2:
                printf("Enter index to delete: ");
                if (scanf("%d", &index) != 1) break;
                getchar();
                deleteLine(&lines, &lineCount, index);
                break;
            case 3:
                printAllLines(lines, lineCount);
                break;
            case 4:
                printf("Enter filename: ");
                fgets(input, MAX_LINE_LENGTH, stdin);
                input[strcspn(input, "\n")] = '\0';
                saveToFile(lines, lineCount, input);
                break;
            case 5:
                printf("Enter filename: ");
                fgets(input, MAX_LINE_LENGTH, stdin);
                input[strcspn(input, "\n")] = '\0';
                loadFromFile(&lines, &lineCount, &capacity, input);
                break;
            case 6:
                shrinkToFit(&lines, lineCount, &capacity);
                printf("Shrunk to fit %d lines.\n", lineCount);
                break;
            case 7:
                freeAll(lines, lineCount);
                exit(EXIT_SUCCESS);
            default:
                printf("Invalid choice.\n");
        }
    }
    freeAll(lines, lineCount);
    return 0;
}

