#include <stdlib.h>
#include <string.h>
#include "undo.h"

// Makes room for one more item, doubling when full
static int reserve(Stack *s)
{
  if (s->size < s->capacity)
    return 1;
  int cap = s->capacity ? s->capacity * 2 : 8;
  Action *items = realloc(s->items, cap * sizeof(Action));
  if (items == NULL)
    return 0;
  s->items = items;
  s->capacity = cap;
  return 1;
}

static void clear(Stack *s)
{
  while (s->size > 0)
    free(s->items[--s->size].text);
}

// Saves the details BEFORE the edit happens
static int prepare(History *h, Action *a, Type type, const TextEditor *ed,
                   int pos, const char *text, int len)
{
  if (!reserve(&h->undo))
    return 0;
  a->text = malloc(len + 1);
  if (a->text == NULL)
    return 0;
  memcpy(a->text, text, len);
  a->text[len] = '\0';
  a->type = type;
  a->line = ed->cursorLine;
  a->pos = pos;
  a->joined = 0;
  return 1;
}

// Pushes the action if the edit worked
static int commit(History *h, Action a, int ok)
{
  if (!ok)
  {
    free(a.text);
    return 0;
  }
  h->undo.items[h->undo.size++] = a;
  clear(&h->redo);
  return 1;
}

int doInsert(TextEditor *ed, History *h, const char *str)
{
  Action a;
  if (*str == '\0')
    return 1; // nothing to insert
  if (!prepare(h, &a, INSERT, ed, ed->cursorPos, str, strlen(str)))
    return 0;
  return commit(h, a, insertText(ed, str));
}

int doNewLine(TextEditor *ed, History *h)
{
  Action a;
  if (!prepare(h, &a, NEWLINE, ed, ed->cursorPos, "", 0))
    return 0;
  return commit(h, a, insertNewLine(ed));
}

int doDelete(TextEditor *ed, History *h, int count)
{
  Action a;
  if (count < 0 || count > ed->cursorPos)
    return 0;
  if (count == 0)
    return 1;
  int start = ed->cursorPos - count;
  if (!prepare(h, &a, DELETE, ed, start, ed->cursor->text + start, count))
    return 0;
  return commit(h, a, deleteCharacters(ed, count));
}

int doDeleteLine(TextEditor *ed, History *h)
{
  Action a;
  const char *text = ed->cursor->text;
  int only = ed->head == ed->tail;
  if (only && *text == '\0')
    return 1; // nothing to delete
  if (!prepare(h, &a, only ? CLEAR_LINE : DELETE_LINE, ed,
               ed->cursorPos, text, strlen(text)))
    return 0;
  deleteLine(ed);
  return commit(h, a, 1);
}

static void goTo(TextEditor *ed, int line, int pos)
{
  while (ed->cursorLine > line)
    moveUp(ed);
  while (ed->cursorLine < line && ed->cursor->next != NULL)
    moveDown(ed);
  ed->cursorPos = pos;
}

// Puts a deleted line back where it was
static int restoreLine(TextEditor *ed, const Action *a)
{
  goTo(ed, a->line, 0);
  if (ed->cursorLine < a->line)
  { // it was the last line
    ed->cursorPos = strlen(ed->cursor->text);
    if (!insertNewLine(ed))
      return 0;
  }
  else
  { // open a gap above
    if (!insertNewLine(ed))
      return 0;
    moveUp(ed);
  }
  if (!insertText(ed, a->text))
  {
    deleteLine(ed);
    return 0;
  }
  ed->cursorPos = a->pos;
  return 1;
}

static int reverse(TextEditor *ed, const Action *a)
{
  int len = strlen(a->text);
  switch (a->type)
  {
  case INSERT:
    goTo(ed, a->line, a->pos + len);
    return deleteCharacters(ed, len);
  case DELETE:
    goTo(ed, a->line, a->pos);
    return insertText(ed, a->text);
  case NEWLINE:
    goTo(ed, a->line, a->pos);
    return joinNextLine(ed);
  case DELETE_LINE:
    return restoreLine(ed, a);
  case CLEAR_LINE:
    goTo(ed, a->line, 0);
    if (!insertText(ed, a->text))
      return 0;
    ed->cursorPos = a->pos;
    return 1;
  }
  return 0;
}

static int repeat(TextEditor *ed, const Action *a)
{
  int len = strlen(a->text);
  switch (a->type)
  {
  case INSERT:
    goTo(ed, a->line, a->pos);
    return insertText(ed, a->text);
  case DELETE:
    goTo(ed, a->line, a->pos + len);
    return deleteCharacters(ed, len);
  case NEWLINE:
    goTo(ed, a->line, a->pos);
    return insertNewLine(ed);
  case DELETE_LINE:
  case CLEAR_LINE:
    goTo(ed, a->line, a->pos);
    deleteLine(ed);
    return 1;
  }
  return 0;
}

// Takes the top action, applies it, moves it to the other stack
static int transfer(TextEditor *ed, Stack *from, Stack *to,
                    int (*apply)(TextEditor *, const Action *))
{
  if (from->size == 0 || !reserve(to))
    return 0;
  if (!apply(ed, &from->items[from->size - 1]))
    return 0;
  to->items[to->size++] = from->items[--from->size];
  return 1;
}

int undo(TextEditor *ed, History *h)
{
  int joined;
  do
  {
    if (!transfer(ed, &h->undo, &h->redo, reverse))
      return 0;
    joined = h->redo.items[h->redo.size - 1].joined;
  } while (joined);
  return 1;
}

int redo(TextEditor *ed, History *h)
{
  do
  {
    if (!transfer(ed, &h->redo, &h->undo, repeat))
      return 0;
  } while (h->redo.size > 0 && h->redo.items[h->redo.size - 1].joined);
  return 1;
}

void freeHistory(History *h)
{
  clear(&h->undo);
  clear(&h->redo);
  free(h->undo.items);
  free(h->redo.items);
}