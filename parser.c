#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>

#define MAX_ARGS 10

int parse(char *input, char *argv[], int max_args) {
  char *p = input;
  int argc = 0;
  bool in_qoutes = false;

  while (*p != '\0' && argc < max_args) {
    while (isspace(*p)) {
      p++;
    }
    if (*p != '\0' && !(in_qoutes)) {
      argv[argc] = p;
    }

    while (*p != '\0') {
      if (*p == '"') {
        in_qoutes = !(in_qoutes);
      } else if (isspace((unsigned char)*p) && !in_qoutes) {
        // Terminate the argument
        *p = '\0';
        // Advance p
        p++;
        // Break out of this inner loop
        break;
      }
      p++;
    }
    argc++;
  }
  return argc;
}

int main(void) {
  char input[256];
  char *argv[MAX_ARGS];

  while (1) {

    printf(">>>");

    if (fgets(input, sizeof(input), stdin) == NULL) {
      break;
    }

    int argc = parse(input, argv, MAX_ARGS);

    for (int i = 0; i < argc; i++) {
      printf("%s", argv[i]);
      printf("\n");
    }

    printf("argc = %d\n", argc);
  }
  return 0;
}
