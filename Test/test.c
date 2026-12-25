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

  insertText(&te, "Helo");
  printEditor(&te);

  /* Inserting in the middle */
  te.cursorPos = 3;
  insertText(&te, "l");
  printEditor(&te);

  /* Inserting at the start */
  te.cursorPos = 0;
  insertText(&te, ">> ");
  printEditor(&te);

  /* Inserting at the end */
  te.cursorPos = strlen(te.cursor->text);
  insertText(&te, "!");
  printEditor(&te);

  freeEditor(&te);

  return 1;

}