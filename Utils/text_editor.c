#include "text_editor.h"
#include "undo.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* Holds the copied line */
static char *clipboard = NULL;

Node *createNode(const char *text)
{

  Node *node = malloc(sizeof(Node));

  if (!node)
    return NULL;

  node->text = malloc(strlen(text) + 1);

  if (!node->text)
  {
    free(node);
    return NULL;
  }

  strcpy(node->text, text);

  node->prev = node->next = NULL;

  return node;
}

/* Editor starting with the empty line first .. just to check */
int initEditor(TextEditor *te)
{

  Node *temp = createNode("");

  te->cursor = te->head = te->tail = temp;

  te->cursorLine = 1;
  te->cursorPos = 0;

  return temp != NULL;
}

void printEditor(const TextEditor *te)
{

  int line = 1;

  for (Node *n = te->head; n != NULL; n = n->next, line++)
  {

    if (n == te->cursor)
      printf("%d: %.*s|%s\n", line, te->cursorPos, n->text, n->text + te->cursorPos);

    else
      printf("%d: %s\n", line, n->text);
  }

  printf("Cursor: Line %d, Column %d\n", te->cursorLine, te->cursorPos);
}

void freeEditor(TextEditor *te)
{

  Node *n = te->head;

  while (n)
  {

    Node *nextt = n->next;

    free(n->text);

    free(n);

    n = nextt;
  }

  te->cursor = te->head = te->tail = NULL;

  free(clipboard);
  clipboard = NULL;
}

int insertText(TextEditor *te, const char *str)
{

  /* require variables */
  int pos = te->cursorPos;
  Node *line = te->cursor;
  int len = strlen(line->text);
  int addLen = strlen(str);

  /* Make the required space to add the str, using realloc */
  char *grown = realloc(line->text, len + addLen + 1); /* +1 for '\0' character */
  if (!grown)
  {
    printf("Failed to reallocate!!\n");
    return 0;
  }

  line->text = grown;

  /* Move the text to the extreme right from the cursor pos upto null character */
  memmove(line->text + pos + addLen, line->text + pos, len - pos + 1);

  // Used memmove because the source and the destination might overlap, whereas strcpy and memcpy don't allow, can corrupt the data

  /* Copy the str at willing location */
  memcpy(line->text + pos, str, addLen);

  /* Move the cursor */
  te->cursorPos += addLen;

  /* Done */
  return 1;
}

int insertNewLine(TextEditor *te)
{

  Node *line = te->cursor;

  /* New node gets the text after the cursor position */
  Node *node = createNode(line->text + te->cursorPos);

  /* Break the text from the current line */
  line->text[te->cursorPos] = '\0';

  /* make the link */
  node->prev = line;
  node->next = line->next;

  if (line->next)
  {
    line->next->prev = node;
  }
  else
    te->tail = node; /* It is the new last node */

  line->next = node;

  /* move the cursor to the new line */
  te->cursorLine++;
  te->cursorPos = 0;
  te->cursor = node;

  /* Done */
  return 1;
}

/* Fixes the column to stay within the current lines range */
void fixCol(TextEditor *te)
{

  int len = strlen(te->cursor->text);

  if (te->cursorPos > len)
  {
    te->cursorPos = len;
  }
}

/* Simple movements of the cursor with respect to taking care of boundaries */

void moveRight(TextEditor *te)
{

  if (te->cursorPos < (int)strlen(te->cursor->text))
    te->cursorPos++;
}

void moveLeft(TextEditor *te)
{

  if (te->cursorPos > 0)
    te->cursorPos--;
}

void moveDown(TextEditor *te)
{

  if (te->cursor->next == NULL)
    return; /* Already at the bottom */

  te->cursor = te->cursor->next;

  te->cursorLine++;

  fixCol(te);
}

void moveUp(TextEditor *te)
{

  if (te->cursor->prev == NULL)
    return; /* Already at the top */

  te->cursor = te->cursor->prev;

  te->cursorLine--;

  fixCol(te);
}

int deleteCharacters(TextEditor *te, int count)
{

  if (count < 0 || count > te->cursorPos)
    return 0; /* Not enough text to delete */

  char *text = te->cursor->text;

  /* Shift the right part to the left includinig '\0' */
  memmove(text + te->cursorPos - count, text + te->cursorPos, strlen(text + te->cursorPos) + 1);

  /* Move the cursor back */
  te->cursorPos -= count;

  return 1;
}

void deleteLine(TextEditor *te)
{

  Node *line = te->cursor;
  te->cursorPos = 0;

  if (line->prev == NULL && line->next == NULL)
  {
    line->text[0] = '\0';
    return;
  }

  /* unlink the line from the above */
  if (line->prev)
    line->prev->next = line->next;
  else
    te->head = line->next;

  /* Unlink the line from the below */
  if (line->next)
    line->next->prev = line->prev;
  else
    te->tail = line->prev;

  /* Move to the next line or up if this was the last */
  if (line->next)
  {
    te->cursor = line->next;
  }
  else
  {
    te->cursor = line->prev;
    te->cursorLine--;
  }

  /* Done */
  free(line->text);
  free(line);
}

int handleCommand(TextEditor *te, History *h, const char *cmd)
{

  int n;
  char extra;

  if (strncmp(cmd, "insert ", 7) == 0)
  {
    if (!doInsert(te, h, cmd + 7))
      printf("Out of memory!!\n");
  }

  else if (strcmp(cmd, "newline") == 0)
  {
    if (!doNewLine(te, h))
      printf("Out of memory!!\n");
  }

  else if (strncmp(cmd, "delete ", 7) == 0)
  {
    if (sscanf(cmd + 7, "%d %c", &n, &extra) != 1)
      printf("Usage: Delete <num>\n");
    else if (!doDelete(te, h, n))
      printf("Cannot delete %d. Characters before cursor: %d\n", n, te->cursorPos);
  }

  else if (strcmp(cmd, "deleteline") == 0)
  {
    if (!doDeleteLine(te, h))
      printf("Out of memory!!\n");
  }

  else if (!strcmp(cmd, "left"))
  {
    moveLeft(te);
  }

  else if (!strcmp(cmd, "right"))
  {
    moveRight(te);
  }

  else if (!strcmp(cmd, "up"))
  {
    moveUp(te);
  }

  else if (!strcmp(cmd, "down"))
  {
    moveDown(te);
  }

  else if (!strcmp(cmd, "print"))
  {
    printEditor(te);
  }

  else if (!strcmp(cmd, "help"))
  {
    printMenu();
  }

  else if (!strcmp(cmd, "exit"))
  {
    return 0;
  }

  else if (strcmp(cmd, "undo") == 0)
  {
    if (!undo(te, h))
      printf("Nothing to undo, or out of memory\n");
  }

  else if (strcmp(cmd, "redo") == 0)
  {
    if (!redo(te, h))
      printf("Nothing to redo, or out of memory\n");
  }

  else if (!strcmp(cmd, "copy"))
  {
    if (!copyLine(te))
      printf("Out of memory!!\n");
  }

  else if (!strcmp(cmd, "cut"))
  {
    if (!copyLine(te) || !doDeleteLine(te, h))
      printf("Out of memory!!\n");
  }

  else if (!strcmp(cmd, "paste"))
  {
    if (!pasteText(te, h))
      printf("Clipboard is empty, or out of memory\n");
  }

  else if (strncmp(cmd, "find ", 5) == 0)
  {
    if (findText(te, cmd + 5) == 0)
      printf("No matches found\n");
  }

  else if (strncmp(cmd, "replace ", 8) == 0)
  {
    /* Expected form: replace "old" "new" */
    char args[256];
    snprintf(args, sizeof args, "%s", cmd + 8);

    char *oldEnd = args[0] == '"' ? strchr(args + 1, '"') : NULL;
    char *newEnd = NULL;

    if (oldEnd && oldEnd > args + 1 && strncmp(oldEnd + 1, " \"", 2) == 0)
      newEnd = strchr(oldEnd + 3, '"');

    if (!newEnd || newEnd[1] != '\0')
      printf("Usage: replace \"old\" \"new\"\n");
    else
    {
      *oldEnd = *newEnd = '\0';
      int count = replaceText(te, h, args + 1, oldEnd + 3);

      if (count < 0)
        printf("Out of memory!!\n");
      else
        printf("Replaced %d occurrence(s)\n", count);
    }
  }

  else
  {
    printf("Unknown command. Try 'help'.\n");
  }

  return 1;
}

int joinNextLine(TextEditor *ed)
{
  Node *line = ed->cursor;
  Node *next = line->next;
  if (next == NULL)
    return 0;

  char *bigger = realloc(line->text, strlen(line->text) + strlen(next->text) + 1);
  if (bigger == NULL)
    return 0;
  line->text = bigger;
  strcat(line->text, next->text);

  line->next = next->next;
  if (next->next != NULL)
    next->next->prev = line;
  else
    ed->tail = line;

  free(next->text);
  free(next);
  return 1;
}

void printMenu(void)
{
  printf("\nCommands:\n"
         "  insert <text>   newline\n"
         "  delete <num>    deleteline\n"
         "  left  right  up  down\n"
         "  undo  redo\n"
         "  copy  cut  paste\n"
         "  find <text>     replace \"old\" \"new\"\n"
         "  print  help  exit\n");
}

int copyLine(const TextEditor *te)
{
  char *copy = malloc(strlen(te->cursor->text) + 1);
  if (!copy)
    return 0;

  strcpy(copy, te->cursor->text);
  free(clipboard);
  clipboard = copy;
  return 1;
}

int pasteText(TextEditor *te, History *h)
{
  if (!clipboard || *clipboard == '\0')
    return 0;

  return doInsert(te, h, clipboard);
}

int findText(const TextEditor *te, const char *word)
{
  char key[256];
  size_t len = strlen(word);
  int line = 1, count = 0;

  /* Remove the surrounding quotes, if given */
  if (len >= 2 && word[0] == '"' && word[len - 1] == '"')
    snprintf(key, sizeof key, "%.*s", (int)(len - 2), word + 1);
  else
    snprintf(key, sizeof key, "%s", word);

  if (*key == '\0')
    return 0;

  for (Node *n = te->head; n; n = n->next, line++)
  {
    for (char *p = strstr(n->text, key); p; p = strstr(p + 1, key))
    {
      printf("Found at Line %d, Column %d\n", line, (int)(p - n->text));
      count++;
    }
  }

  return count;
}

int replaceText(TextEditor *te, History *h, const char *oldText, const char *newText)
{
  Node *savedNode = te->cursor;
  int savedLine = te->cursorLine;
  int savedPos = te->cursorPos;

  int oldLen = strlen(oldText);
  int newLen = strlen(newText);
  int first = h->undo.size;
  int line = 1, count = 0, ok = 1;

  if (oldLen == 0)
    return 0;

  for (Node *n = te->head; n && ok; n = n->next, line++)
  {
    int offset = 0;
    char *p;

    while (ok && (p = strstr(n->text + offset, oldText)) != NULL)
    {
      int col = p - n->text;

      te->cursor = n;
      te->cursorLine = line;
      te->cursorPos = col + oldLen;

      ok = doDelete(te, h, oldLen) && doInsert(te, h, newText);

      offset = col + newLen; /* Skip the new text */
      count++;
    }
  }

  /* One undo should revert the whole replace */
  for (int i = first + 1; i < h->undo.size; i++)
    h->undo.items[i].joined = 1;

  te->cursor = savedNode;
  te->cursorLine = savedLine;
  te->cursorPos = savedPos;
  fixCol(te);

  return ok ? count : -1;
}
