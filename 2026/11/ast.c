#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int checkConditional(long long acc, char sign, long long compare) {
  switch (sign) {
    case '>':
      return acc > compare;
    case '<':
      return acc < compare;
    default:
      return 1;
  }
}

long long evaluate(long long acc, char instruction[64]) {
  char *token = strtok(instruction, " ");
  if (strcmp(token, "acc") == 0) {
    token = strtok(NULL, "\n");
    long long value, compare;
    char sign = 0;
    sscanf(token, "+ %lld if acc %c %lld", &value, &sign, &compare);

    return checkConditional(acc, sign, compare) ? acc + value : acc;
  } else {
    long long value = atoll(token);
    token = strtok(NULL, "\n");
    long long compare;
    char sign;
    sscanf(token, "- acc if acc %c %lld", &sign, &compare);

    return checkConditional(acc, sign, compare) ? value - acc : acc;
  }
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("[ERROR] Missing parameter <filename>\n");
    exit(EXIT_FAILURE);
  }

  char *filename = argv[1];

  FILE *fp = NULL;
  if ((fp = fopen(filename, "r")) == NULL) {
      printf("[ERROR] Failed to open file %s\n", filename);
      exit(EXIT_FAILURE);
  }

  long long acc = 2026;

  char line[64];
  while(fgets(line, 64, fp)) {
    acc = evaluate(acc, &line[6]);
  }
  fclose(fp);

  printf("Part 1: %lld\n", acc);
}
