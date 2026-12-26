#include "text_editor.h"
#include <stdio.h>
#include <string.h>

int main(){

  TextEditor te;

  if(!initEditor(&te)) {
    puts("Failed!!");
    return 0;
  }

  // printEditor(&te);

  // freeEditor(&te);

  // insertText(&te, "Helo");
  // printEditor(&te);

  // /* Inserting in the middle */
  // te.cursorPos = 3;
  // insertText(&te, "l");
  // printEditor(&te);

  // /* Inserting at the start */
  // te.cursorPos = 0;
  // insertText(&te, ">> ");
  // printEditor(&te);

  // /* Inserting at the end */
  // te.cursorPos = strlen(te.cursor->text);
  // insertText(&te, "!");
  // printEditor(&te);

  /* New line in the middle */
  insertText(&te, "HelloWorld");
  te.cursorPos = 5;
  insertNewLine(&te);
  printEditor(&te);

  /* New line at the end of the line */
  te.cursorPos = strlen(te.cursor->text);
  insertNewLine(&te);
  printEditor(&te);

  /* New line at the start */
  te.cursor = te.head;
  te.cursorLine = 1;
  te.cursorPos = 0;
  insertNewLine(&te);
  printEditor(&te);

  /* verify the links */
  for(Node *node = te.tail; node; node = node->prev){
    printf("[%s] ", node->text);
  }

  puts("");

  freeEditor(&te);

  return 1;

}