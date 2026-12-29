#ifndef TEXT_H
#define TEXT_H

/* Full definition is in undo.h */
typedef struct History History;

/* A double linked list to store line by line in each individual node */
typedef struct Node{
  char *text; /* DLL of String .. simply */
  struct Node *next; /* pointer to the prev node */
  struct Node *prev; /* pointer to the next node */
} Node;

/* Heart structure of Text Editor contains all metadata regarding everything that this project needs */
typedef struct{
  Node *head; /* Pointer to the first line */
  Node *tail; /* Pointer to the last line */
  Node *cursor; /* Pointer to the current line */
  int cursorLine; /* Line number of the cursor */
  int cursorPos; /* Column number of the cursor */
} TextEditor;

/* Makes one line(Node) with its own copy of the text */
Node *createNode(const char *text);

/* Initializes text editor with default values that are required, returns 1 on success and 0 on failure */
int initEditor(TextEditor *te);

/* Print the Editor with proper format for better user experience */
void printEditor(const TextEditor *te);

/* Free the entire Editor pointed to by te */
void freeEditor(TextEditor *te);

/* Insert the text str at the cursor position, start, middle or at the end */
int insertText(TextEditor *te, const char *str);

/* Breaks the text after the cursor pos into a brand new line, creates a link */
int insertNewLine(TextEditor *te);


// Cursor Movements

void moveRight(TextEditor *te);
void moveLeft(TextEditor *te);
void moveUp(TextEditor *te);
void moveDown(TextEditor *te);
void fixCol(TextEditor *te);


/* Delete the count number of characters from the cursor line, returns 0 if it can't delete the specified count characters, 1 on success */
int deleteCharacters(TextEditor *te, int count);

/* Delte the cursor's line */
void deleteLine(TextEditor *te);

/* Reroute the commands, Returns 0 to quit and 1 to continue */
int handleCommand(TextEditor *te, History *h, const char *cmd);

int joinNextLine(TextEditor *ed);

void printMenu(void);

/* Copy the cursor's line to the clipboard, returns 1 on success */
int copyLine(const TextEditor *te);

/* Insert the clipboard at the cursor position, returns 0 if empty or out of memory */
int pasteText(TextEditor *te, History *h);

/* Print every match of word, returns the number of matches */
int findText(const TextEditor *te, const char *word);

/* Replace every match, returns the number replaced or -1 on failure */
int replaceText(TextEditor *te, History *h, const char *oldText, const char *newText);

#endif