#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>

#define MAX_INPUT 4096
#define MAX_ARGS 32

int utok(char *input, char *argv[], int max_args) {
  char *p = input;
  char *write = input;
  int argc = 0;
  bool in_quotes = false;

  while (*p != '\0' && argc < max_args) {
    // Skip leading whitespace
    while (isspace((unsigned char)*p)) {
      p++;
    }

    // If reached the end of the string, stop parsing
    if (*p == '\0') {
      break;
    }

    // Found a valid token start
    argv[argc] = write;

    // Parse characters until the end of the token
    while (*p != '\0') {
      if (*p == '"') {
        in_quotes = !in_quotes;
        p++; // Skip the quote character itself
      } else if (isspace((unsigned char)*p) && !in_quotes) {
        p++; // Skip the whitespace
        break;
      } else {
        *write = *p;
        write++;
        p++;
      }
    }

    // Null-terminate the current token
    *write = '\0';
    write++; // Move write pointer forward for the next token
    argc++;
  }

  return argc;
}

int main(void) {
  char input[MAX_INPUT];
  char *argv[MAX_ARGS];
  while (true) {
    printf(">>>");
    if (fgets(input, sizeof(input), stdin) == NULL) {
      break;
    }

    int argc = utok(input, argv, MAX_ARGS);

    for (int i = 0; i < argc; i++) {
      printf("%s\n", argv[i]);
    }
    printf("argc=%d\n", argc);
  }
}
