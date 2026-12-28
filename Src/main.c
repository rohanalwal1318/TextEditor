#include <stdio.h>
#include "text_editor.h"
#include <string.h>

int main(void)
{
  TextEditor te;
  char cmd[256];

  if (!initEditor(&te))
  {
    printf("Out of memory\n");
    return 1;
  }
  printMenu();

  while (1)
  {
    printf("\nEnter command: ");
    if (fgets(cmd, sizeof cmd, stdin) == NULL)
      break; // Ctrl+D

    // Reject input that doesn't fit in the buffer
    if (strchr(cmd, '\n') == NULL && !feof(stdin))
    {
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
      {
      }
      printf("Command too long\n");
      continue;
    }
    cmd[strcspn(cmd, "\r\n")] = '\0'; // remove the Enter

    if (!handleCommand(&te, cmd))
      break;
  }

  freeEditor(&te);
  return 0;
}