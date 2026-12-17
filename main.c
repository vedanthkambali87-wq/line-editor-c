#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LINE 256
#define MAX_INPUT 512

typedef struct Node {
    char text[MAX_LINE];
    struct Node *next;
} Node;

static Node *head = NULL;

static void strip_newline(char *s) {
    s[strcspn(s, "\r\n")] = '\0';
}

static int read_input(char *dest, size_t size) {
    int ch;
    if (!fgets(dest, (int)size, stdin)) return 0;
    if (strchr(dest, '\n') == NULL && !feof(stdin)) {
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        puts("Error: input too long.");
        return -1;
    }
    strip_newline(dest);
    return 1;
}

static int count_lines(void) {
    int count = 0;
    for (Node *p = head; p != NULL; p = p->next) count++;
    return count;
}

static Node *make_node(const char *text) {
    Node *node = malloc(sizeof *node);
    if (!node) return NULL;
    strcpy(node->text, text);
    node->next = NULL;
    return node;
}

static void clear_lines(void) {
    while (head) {
        Node *old = head;
        head = head->next;
        free(old);
    }
}

static int append_to(Node **list, const char *text) {
    Node *node = make_node(text);
    if (!node) return 0;
    if (!*list) {
        *list = node;
    } else {
        Node *last = *list;
        while (last->next) last = last->next;
        last->next = node;
    }
    return 1;
}

static void insert_line(int position, const char *text) {
    int length = count_lines();
    if (position < 1 || position > length + 1) {
        printf("Error: position must be between 1 and %d.\n", length + 1);
        return;
    }
    Node *node = make_node(text);
    if (!node) { puts("Error: out of memory."); return; }
    if (position == 1) {
        node->next = head;
        head = node;
    } else {
        Node *previous = head;
        for (int i = 1; i < position - 1; i++) previous = previous->next;
        node->next = previous->next;
        previous->next = node;
    }
    printf("Inserted line %d.\n", position);
}

static void delete_line(int position) {
    int length = count_lines();
    if (position < 1 || position > length) {
        printf("Error: position must be between 1 and %d.\n", length);
        return;
    }
    Node *old;
    if (position == 1) {
        old = head;
        head = head->next;
    } else {
        Node *previous = head;
        for (int i = 1; i < position - 1; i++) previous = previous->next;
        old = previous->next;
        previous->next = old->next;
    }
    free(old);
    printf("Deleted line %d.\n", position);
}

static void edit_line(int position, const char *text) {
    int length = count_lines();
    if (position < 1 || position > length) {
        printf("Error: position must be between 1 and %d.\n", length);
        return;
    }
    Node *p = head;
    for (int i = 1; i < position; i++) p = p->next;
    strcpy(p->text, text);
    printf("Edited line %d.\n", position);
}

static void display_lines(void) {
    if (!head) { puts("(document is empty)"); return; }
    int index = 1;
    for (Node *p = head; p; p = p->next) printf("%d: %s\n", index++, p->text);
}

static void save_file(const char *path) {
    FILE *file = fopen(path, "w");
    if (!file) { perror("Error opening file for writing"); return; }
    for (Node *p = head; p; p = p->next) {
        if (fprintf(file, "%s\n", p->text) < 0) {
            perror("Error writing file");
            fclose(file);
            return;
        }
    }
    if (fclose(file) != 0) { perror("Error closing file"); return; }
    printf("Saved %d line(s) to %s.\n", count_lines(), path);
}

static void load_file(const char *path) {
    FILE *file = fopen(path, "r");
    if (!file) { perror("Error opening file for reading"); return; }
    Node *loaded = NULL;
    char buffer[MAX_INPUT];
    int count = 0, success = 1;
    while (fgets(buffer, sizeof buffer, file)) {
        size_t len = strlen(buffer);
        if (len && buffer[len - 1] != '\n' && !feof(file)) {
            int ch;
            while ((ch = fgetc(file)) != '\n' && ch != EOF) {}
            fprintf(stderr, "Error: source contains a line longer than %d characters.\n", MAX_LINE - 1);
            success = 0;
            break;
        }
        strip_newline(buffer);
        if (strlen(buffer) >= MAX_LINE) {
            fprintf(stderr, "Error: source contains a line longer than %d characters.\n", MAX_LINE - 1);
            success = 0;
            break;
        }
        if (!append_to(&loaded, buffer)) { puts("Error: out of memory."); success = 0; break; }
        count++;
    }
    if (ferror(file)) { perror("Error reading file"); success = 0; }
    if (fclose(file) != 0) { perror("Error closing file"); success = 0; }
    if (!success) {
        while (loaded) { Node *old = loaded; loaded = loaded->next; free(old); }
        return;
    }
    clear_lines();
    head = loaded;
    printf("Loaded %d line(s) from %s.\n", count, path);
}

static void show_help(void) {
    puts("\n=== LINE EDITOR COMMANDS ===");
    puts("1  Insert a line at a 1-based position (1 to count+1)");
    puts("2  Delete a line at a 1-based position");
    puts("3  Replace the text of an existing line");
    puts("4  Display all lines with line numbers");
    puts("5  Save current document to a file");
    puts("6  Load document from a file (replaces current content)");
    puts("7  Show this help");
    puts("8  Exit (unsaved content is discarded)");
    puts("Text may contain spaces; maximum 255 characters per line.");
}

static int read_position(const char *prompt, int *value) {
    char input[64], extra;
    printf("%s", prompt);
    int status = read_input(input, sizeof input);
    if (status != 1) return status;
    if (sscanf(input, "%d %c", value, &extra) != 1) {
        puts("Error: enter a whole-number position.");
        return -1;
    }
    return 1;
}

int main(void) {
    char input[MAX_INPUT];
    int choice, position, status;
    puts("Line Editor using Singly Linked List (C)");
    show_help();
    for (;;) {
        printf("\nCommand (1-8): ");
        status = read_input(input, sizeof input);
        if (status == 0) break;
        if (status < 0) continue;
        char extra;
        if (sscanf(input, "%d %c", &choice, &extra) != 1) {
            puts("Error: enter a command number from 1 to 8.");
            continue;
        }
        if (choice == 8) { puts("Goodbye."); break; }
        if (choice == 4) { display_lines(); continue; }
        if (choice == 7) { show_help(); continue; }
        if (choice < 1 || choice > 8) { puts("Error: unknown command."); continue; }
        if (choice <= 3) {
            status = read_position("Line position: ", &position);
            if (status == 0) break;
            if (status < 0) continue;
            if (choice == 2) { delete_line(position); continue; }
            printf("Text: ");
            status = read_input(input, MAX_LINE);
            if (status == 0) break;
            if (status < 0) continue;
            if (choice == 1) insert_line(position, input);
            else edit_line(position, input);
        } else {
            printf("File path: ");
            status = read_input(input, sizeof input);
            if (status == 0) break;
            if (status < 0) continue;
            if (!input[0]) { puts("Error: file path cannot be empty."); continue; }
            if (choice == 5) save_file(input);
            else load_file(input);
        }
    }
    clear_lines();
    return 0;
}
