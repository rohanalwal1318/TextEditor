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


  /** New Line test */

  // /* New line in the middle */
  // insertText(&te, "HelloWorld");
  // te.cursorPos = 5;
  // insertNewLine(&te);
  // printEditor(&te);

  // /* New line at the end of the line */
  // te.cursorPos = strlen(te.cursor->text);
  // insertNewLine(&te);
  // printEditor(&te);

  // /* New line at the start */
  // te.cursor = te.head;
  // te.cursorLine = 1;
  // te.cursorPos = 0;
  // insertNewLine(&te);
  // printEditor(&te);

  // /* verify the links */
  // for(Node *node = te.tail; node; node = node->prev){
  //   printf("[%s] ", node->text);
  // }

  // puts("");



  /** Cursor Movement test */

  // insertText(&te, "Hello");
  // insertNewLine(&te);
  // insertText(&te, "Hi");

  // /* 1. Move up */
  // moveUp(&te);
  // printEditor(&te);

  // /* Test right */
  // for(int i=0; i<4; i++) moveRight(&te);
  // printEditor(&te);

  // /* Test down 2 times */
  // moveDown(&te);
  // moveDown(&te);
  // printEditor(&te);

  // /* Test left and up combinely */
  // for(int i=0; i<3; i++) moveLeft(&te);
  // moveUp(&te);
  // moveUp(&te);
  // printEditor(&te);


  /** Delete characters and Delete Line test */

  insertText(&te, "Hello");
  insertNewLine(&te);
  insertText(&te, "Programming is fun");
  printEditor(&te);

  deleteCharacters(&te, 6);
  printEditor(&te);

  deleteLine(&te);
  printEditor(&te);

  freeEditor(&te);

  return 1;

}