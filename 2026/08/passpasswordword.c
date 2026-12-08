#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

  char seed[16];
  int start, length;

  int lc = 0;
  char line[32];
  while(fgets(line, 32, fp)) {
    switch (lc++) {
      case 0:
        sscanf(line, "Seed: %s", seed);
        break;
      case 1:
        sscanf(line, "Password start: %d", &start);
        break;
      case 2:
        sscanf(line, "Password length: %d", &length);
        break;
      default:
        break;
    }
  }
  fclose(fp);

  char passwordExpansion[4048] = {0};
  strcpy(passwordExpansion, seed);
  int curLength = strlen(passwordExpansion), step = 0;
  do {
    for (int i = 2 * step; i >= step; i--) {
      passwordExpansion[curLength++] = passwordExpansion[i];
    }
  } while (curLength < (start + length) && ++step);


  char password[32];
  strncpy(password, &passwordExpansion[start-1], length);
  printf("Part 1: %s\n", password);
}
