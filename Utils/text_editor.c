#include "text_editor.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


Node *createNode(const char *text){

  Node *node = malloc(sizeof(Node));

  if(!node) return NULL;

  node->text = malloc(strlen(text) + 1);

  if(!node->text){
    free(node);
    return NULL;
  }

  strcpy(node->text, text);

  node->prev = node->next = NULL;

  return node;

}


/* Editor starting with the empty line first .. just to check */
int initEditor(TextEditor *te){

  Node *temp = createNode("");

  te->cursor = te->head = te->tail = temp;

  te->cursorLine = 1;
  te->cursorPos = 0;

  return temp != NULL;

}

void printEditor(const TextEditor *te){

  int line = 1;

  for(Node *n = te->head; n != NULL; n = n->next, line++){
    
    if(n == te->cursor) printf("%d: %.*s|%s\n", line, te->cursorPos, n->text, n->text + te->cursorPos);

    else printf("%d: %s\n", line, n->text);

  }

  printf("Cursor: Line %d, Column %d\n", te->cursorLine, te->cursorPos);

}

void freeEditor(TextEditor *te){

  Node *n = te->head;

  while(n){

    Node *nextt = n->next;

    free(n->text);

    free(n);

    n = nextt;

  }

  te->cursor = te->head = te->tail = NULL;

}