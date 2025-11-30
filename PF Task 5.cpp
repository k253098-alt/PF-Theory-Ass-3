#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

typedef struct {
    char **lines;
    int count;
    int capacity;
} Editor;

static void fatal(const char *msg) {
    perror(msg);
    fprintf(stderr, "Fatal error - exiting.\n");
    exit(EXIT_FAILURE);
}

char *read_line_dynamic(FILE *stream) {
    size_t bufcap = 128;
    size_t len = 0;
    char *buf = malloc(bufcap);
    if (!buf) fatal("malloc");

    int ch;
    while ((ch = fgetc(stream)) != EOF) {
        if (ch == '\r') continue;
        if (ch == '\n') break;
        if (len + 1 >= bufcap) {
            
            size_t newcap = bufcap * 2;
            char *tmp = realloc(buf, newcap);
            if (!tmp) {
                free(buf);
                fatal("realloc");
            }
            buf = tmp;
            bufcap = newcap;
        }
        buf[len++] = (char)ch;
    }

    if (len == 0 && ch == EOF) {
        free(buf);
        return NULL;
    }

    buf[len] = '\0';
    
    char *res = realloc(buf, len + 1);
    if (!res) {
        
        res = buf;
    }
    return res;
}

void initEditor(Editor *ed) {
    ed->lines = malloc(sizeof(char *) * 4);
    if (!ed->lines) fatal("malloc");
    ed->count = 0;
    ed->capacity = 4;
}

void freeAll(Editor *ed) {
    if (!ed) return;
    for (int i = 0; i < ed->count; ++i) {
        free(ed->lines[i]);
    }
    free(ed->lines);
    ed->lines = NULL;
    ed->count = 0;
    ed->capacity = 0;
}

void ensureCapacity(Editor *ed, int newCapacity) {
    if (newCapacity <= ed->capacity) return;
    char **tmp = realloc(ed->lines, sizeof(char *) * newCapacity);
    if (!tmp) fatal("realloc");
    ed->lines = tmp;
    ed->capacity = newCapacity;
}

void appendLinePtr(Editor *ed, char *linePtr) {
    if (ed->count + 1 > ed->capacity) {
        ensureCapacity(ed, ed->capacity * 2);
    }
    ed->lines[ed->count++] = linePtr;
}

void insertLine(Editor *ed, int index, const char *text) {
    if (index < 0 || index > ed->count) {
        printf("Error: index out of range (0..%d)\n", ed->count);
        return;
    }
    size_t len = strlen(text);
    char *copy = malloc(len + 1);
    if (!copy) fatal("malloc");
    memcpy(copy, text, len + 1);

    if (ed->count + 1 > ed->capacity) {
        ensureCapacity(ed, ed->capacity * 2);
    }
    if (index < ed->count) {
        memmove(&ed->lines[index + 1], &ed->lines[index], sizeof(char *) * (ed->count - index));
    }
    ed->lines[index] = copy;
    ed->count++;
}

void deleteLine(Editor *ed, int index) {
    if (index < 0 || index >= ed->count) {
        printf("Error: index out of range (0..%d)\n", ed->count - 1);
        return;
    }
    free(ed->lines[index]);
    if (index < ed->count - 1) {
        memmove(&ed->lines[index], &ed->lines[index + 1], sizeof(char *) * (ed->count - index - 1));
    }
    ed->count--;

}

void printAllLines(const Editor *ed) {
    if (ed->count == 0) {
        printf("[Buffer is empty]\n");
        return;
    }
    for (int i = 0; i < ed->count; ++i) {
        printf("%4d: %s\n", i, ed->lines[i]);
    }
}

void shrinkToFit(Editor *ed) {
    if (ed->count == 0) {
    
        free(ed->lines);
        ed->lines = malloc(sizeof(char *) * 2);
        if (!ed->lines) fatal("malloc");
        ed->capacity = 2;
        return;
    }
    char **tmp = realloc(ed->lines, sizeof(char *) * ed->count);
    if (!tmp) {
    
        printf("Warning: shrinkToFit realloc failed, keeping existing capacity %d\n", ed->capacity);
        return;
    }
    ed->lines = tmp;
    ed->capacity = ed->count;
}

int saveToFile(const Editor *ed, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("fopen for writing");
        return 0;
    }
    for (int i = 0; i < ed->count; ++i) {
        if (fprintf(fp, "%s\n", ed->lines[i]) < 0) {
            perror("fprintf");
            fclose(fp);
            return 0;
        }
    }
    if (fclose(fp) == EOF) {
        perror("fclose");
        return 0;
    }
    return 1;
}

int loadFromFile(Editor *ed, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("fopen for reading");
        return 0;
    }

    freeAll(ed);
    initEditor(ed);

    char *line;
    while ((line = read_line_dynamic(fp)) != NULL) {
        appendLinePtr(ed, line);
    }

    if (fclose(fp) == EOF) {
        perror("fclose");
        return 0;
    }
    return 1;
}

int readIntPrompt(const char *prompt, int *out) {
    char buf[64];
    printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    char *endptr;
    long val = strtol(buf, &endptr, 10);
    if (endptr == buf) return 0;
    *out = (int)val;
    return 1;
}

char *readUserLine(const char *prompt) {
    printf("%s", prompt);
    char *line = read_line_dynamic(stdin);
    if (!line) {
        
        line = malloc(1);
        if (!line) fatal("malloc");
        line[0] = '\0';
    }
    return line;
}

void printHelp(void) {
    printf("Commands:\n");
    printf("  i  - insert a line at index\n");
    printf("  a  - append a new line at end\n");
    printf("  d  - delete a line at index\n");
    printf("  p  - print all lines\n");
    printf("  s  - save buffer to file\n");
    printf("  l  - load buffer from file (replaces current buffer)\n");
    printf("  r  - shrinkToFit (reduce pointer-array memory)\n");
    printf("  h  - help\n");
    printf("  q  - quit\n");
    printf("\nIndex values range from 0 to count (insert at count appends).\n");
}

int main(void) {
    Editor ed;
    initEditor(&ed);

    printf("Minimal Line-Based Text Editor Buffer\n");
    printf("Each line is stored in exactly the memory it needs (strlen+1).\n");
    printHelp();

    while (1) {
        printf("\n> ");
        char cmdbuf[32];
        if (!fgets(cmdbuf, sizeof(cmdbuf), stdin)) {
            printf("\nEnd of input. Exiting.\n");
            break;
        }
      
        char *cmd = cmdbuf;
        while (*cmd == ' ' || *cmd == '\t') cmd++;
        if (*cmd == '\n' || *cmd == '\0') continue;

        switch (cmd[0]) {
            case 'i': {
                int idx;
                if (!readIntPrompt("Insert at index: ", &idx)) {
                    printf("Invalid index.\n");
                    break;
                }
                char *text = readUserLine("Enter text: ");
                insertLine(&ed, idx, text);
                free(text);
                printf("Inserted.\n");
                break;
            }

            case 'a': {
                char *text = readUserLine("Enter text to append: ");
                appendLinePtr(&ed, text);
                printf("Appended.\n");
                break;
            }

            case 'd': {
                int idx;
                if (!readIntPrompt("Delete index: ", &idx)) {
                    printf("Invalid index.\n");
                    break;
                }
                deleteLine(&ed, idx);
                printf("Deleted if index valid.\n");
                break;
            }

            case 'p':
                printAllLines(&ed);
                break;

            case 's': {
                char *fname = readUserLine("Filename to save to: ");
                if (saveToFile(&ed, fname)) {
                    printf("Saved to '%s'.\n", fname);
                } else {
                    printf("Failed to save to '%s'.\n", fname);
                }
                free(fname);
                break;
            }

            case 'l': {
                char *fname = readUserLine("Filename to load from: ");
                if (loadFromFile(&ed, fname)) {
                    printf("Loaded from '%s'.\n", fname);
                } else {
                    printf("Failed to load from '%s'.\n", fname);
                }
                free(fname);
                break;
            }

            case 'r':
                shrinkToFit(&ed);
                printf("shrinkToFit done (capacity == count now).\n");
                break;

            case 'h':
                printHelp();
                break;

            case 'q':
                printf("Exiting. Freeing memory...\n");
                freeAll(&ed);
                return 0;

            default:
                printf("Unknown command. 'h' for help.\n");
                break;
        }
    }

    freeAll(&ed);
    return 0;
}