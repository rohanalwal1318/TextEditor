#ifndef UNDO_H
#define UNDO_H
#include "text_editor.h"

typedef enum { INSERT, DELETE, NEWLINE, DELETE_LINE, CLEAR_LINE } Type;

typedef struct {
    Type type;
    char *text;      // text that was added or removed
    int line, pos;   // where it happened
} Action;

typedef struct {
    Action *items;
    int size, capacity;
} Stack;

typedef struct { Stack undo, redo; } History;

// Edits that are remembered
int doInsert(TextEditor *ed, History *h, const char *str);
int doNewLine(TextEditor *ed, History *h);
int doDelete(TextEditor *ed, History *h, int count);
int doDeleteLine(TextEditor *ed, History *h);

int undo(TextEditor *ed, History *h);
int redo(TextEditor *ed, History *h);
void freeHistory(History *h);

#endif