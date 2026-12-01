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

  int counts[1024];
  memset(counts, 0, sizeof(int) * 1024);

  char line[8];
  while(fgets(line, 8, fp)) {
    counts[atoi(line)]++;
  }
  fclose(fp);

  int max1 = 0, max2 = 0, max3 = 0, max1i = 0, max2i = 0, max3i = 0;
  int min1 = 1024, min2 = 1024, min3 = 1024, min1i = 1024, min2i = 1024, min3i = 1024;

  for (int i = 1; i < 1024; i++) {
    if (counts[i] > max1) {
      max3 = max2;
      max3i = max2i;
      max2 = max1;
      max2i = max1i;
      max1 = counts[i];
      max1i = i;
    } else if (counts[i] > max2) {
      max3 = max2;
      max3i = max2i;
      max2 = counts[i];
      max2i = i;
    } else if (counts[i] > max3) {
      max3 = counts[i];
      max3i = i;
    }
    if (counts[i] > 0) {
      if (counts[i] < min1) {
        min3 = min2;
        min3i = min2i;
        min2 = min1;
        min2i = min1i;
        min1 = counts[i];
        min1i = i;
      } else if (counts[i] < min2) {
        min3 = min2;
        min3i = min2i;
        min2 = counts[i];
        min2i = i;
      } else if (counts[i] < min3) {
        min3 = counts[i];
        min3i = i;
      }
    }
  }

  printf("Part 1: %d\n", max1i * max2i * max3i);
  printf("Part 2: %d\n", min1i * min2i * min3i);
}
