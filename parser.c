#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>

#define MAX_ARGS 10

int parse(char *input, char *argv[], int max_args) {
  char *p = input;
  int argc = 0;

  while (*p != '\0' && argc < max_args) {
    while (isspace(*p)) {
      p++;
    }
    if (*p != '\0') {
      argv[argc] = p;
    }

    while (!isspace(*p) && *p != '\0') {
      p++;
    }

    if (isspace(*p)) {
      *p = '\0';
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
