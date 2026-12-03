#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int max(int a, int b) {
  return a > b ? a : b;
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

  char forest[150][150];
  int forestSize = 0;

  int lc = 0;
  char line[150];
  while(fgets(line, 150, fp)) {
    if (!forestSize) forestSize = strlen(line) - 1;
    memcpy(forest[lc++], line, sizeof(char) * forestSize);
  }
  fclose(fp);

  int part1 = 0;

  for (int r = 0; r < forestSize - 1; r++) {
    for (int c = 0; c < forestSize - 1; c++) {
      if (forest[r][c] == '#') {
        for (int probe = 1; max(r, c) + probe < forestSize; probe++) {
          if (forest[r][c + probe] == '#' && forest[r + probe][c] == '#' && forest[r + probe][c + probe] == '#') {
            part1++;
          }
        }
      }
    }
  }

  printf("Part 1: %d\n", part1);
}
