#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 4
#define MAX_INPUT 1024

typedef struct {
    char **lines;
    int count;
    int capacity;
} TextBuffer;

void initBuffer(TextBuffer *tb) {
    tb->count = 0;
    tb->capacity = INITIAL_CAPACITY;
    tb->lines = (char**)malloc(tb->capacity * sizeof(char*));
    if (!tb->lines) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
}

void ensureCapacity(TextBuffer *tb, int needed) {
    if (needed <= tb->capacity) return;
    tb->capacity *= 2;
    tb->lines = (char**)realloc(tb->lines, tb->capacity * sizeof(char*));
    if (!tb->lines) {
        fprintf(stderr, "Memory reallocation failed\n");
        exit(1);
    }
}

void appendLine(TextBuffer *tb, const char *text) {
    ensureCapacity(tb, tb->count + 1);
    tb->lines[tb->count] = (char*)malloc(strlen(text) + 1);
    if (!tb->lines[tb->count]) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    strcpy(tb->lines[tb->count], text);
    tb->count++;
}

void insertLine(TextBuffer *tb, int index, const char *text) {
    if (index < 0 || index > tb->count) {
        printf("Invalid index\n");
        return;
    }
    ensureCapacity(tb, tb->count + 1);
    for (int i = tb->count; i > index; i--) {
        tb->lines[i] = tb->lines[i - 1];
    }
    tb->lines[index] = (char*)malloc(strlen(text) + 1);
    if (!tb->lines[index]) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    strcpy(tb->lines[index], text);
    tb->count++;
}

void deleteLine(TextBuffer *tb, int index) {
    if (index < 0 || index >= tb->count) {
        printf("Invalid index\n");
        return;
    }
    free(tb->lines[index]);
    for (int i = index; i < tb->count - 1; i++) {
        tb->lines[i] = tb->lines[i + 1];
    }
    tb->count--;
}

void printAllLines(TextBuffer *tb) {
    if (tb->count == 0) {
        printf("[Buffer is empty]\n");
        return;
    }
    for (int i = 0; i < tb->count; i++) {
        printf("%d: %s\n", i, tb->lines[i]);
    }
}

void shrinkToFit(TextBuffer *tb) {
    tb->lines = (char**)realloc(tb->lines, tb->count * sizeof(char*));
    if (!tb->lines && tb->count > 0) {
        fprintf(stderr, "Memory shrink failed\n");
        exit(1);
    }
    tb->capacity = tb->count;
}

void freeAll(TextBuffer *tb) {
    for (int i = 0; i < tb->count; i++) {
        free(tb->lines[i]);
    }
    free(tb->lines);
}

void saveToFile(TextBuffer *tb, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        fprintf(stderr, "File open failed\n");
        exit(1);
    }
    for (int i = 0; i < tb->count; i++) {
        fprintf(fp, "%s\n", tb->lines[i]);
    }
    fclose(fp);
}

void loadFromFile(TextBuffer *tb, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "File open failed\n");
        exit(1);
    }
    freeAll(tb);
    initBuffer(tb);
    char buffer[MAX_INPUT];
    while (fgets(buffer, sizeof(buffer), fp)) {
        buffer[strcspn(buffer, "\n")] = '\0';
        appendLine(tb, buffer);
    }
    fclose(fp);
}

int main() {
    TextBuffer tb;
    initBuffer(&tb);

    int choice;
    char buffer[MAX_INPUT];
    do {
        printf("\n--- Text Editor Menu ---\n");
        printf("1. Add line\n");
        printf("2. Insert line at index\n");
        printf("3. Delete line\n");
        printf("4. Print all lines\n");
        printf("5. Shrink to fit\n");
        printf("6. Save to file\n");
        printf("7. Load from file\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                printf("Enter line: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = '\0';
                appendLine(&tb, buffer);
                break;
            case 2: {
                int idx;
                printf("Enter index: ");
                scanf("%d", &idx);
                getchar();
                printf("Enter line: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = '\0';
                insertLine(&tb, idx, buffer);
                break;
            }
            case 3: {
                int idx;
                printf("Enter index to delete: ");
                scanf("%d", &idx);
                getchar();
                deleteLine(&tb, idx);
                break;
            }
            case 4:
                printAllLines(&tb);
                break;
            case 5:
                shrinkToFit(&tb);
                printf("Shrunk capacity to %d\n", tb.capacity);
                break;
            case 6:
                printf("Enter filename: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = '\0';
                saveToFile(&tb, buffer);
                break;
            case 7:
                printf("Enter filename: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = '\0';
                loadFromFile(&tb, buffer);
                break;
            case 8:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 8);

    freeAll(&tb);
    return 0;
}
