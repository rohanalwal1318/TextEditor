#include "text_editor.h"
#include <stdio.h>

int main(){

  TextEditor te;

  if(!initEditor(&te)) {
    puts("Failed!!");
    return 0;
  }

  printEditor(&te);

  freeEditor(&te);

  return 1;

}