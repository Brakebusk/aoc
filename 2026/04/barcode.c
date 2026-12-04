#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char colors[] = {'r','o','y','g','b','v'};

int test(int mask[16], char barcode[16], int barcodeLength) {
  int ml;
  char mc[16];
  for (ml = 0; mask[ml] > -1; ml++) {
    mc[ml] = colors[mask[ml]];
  }
  ml--;

  for (int i = 0; i < barcodeLength; i++) {
    if (barcode[i] != '?' && mc[i % ml] != barcode[i]) return 0;
  }
  return ml;
}

int getShortestPatternLength(char barcode[16], int barcodeLength) {
  int mask[16];
  for (int i = 0; i < 16; i++) mask[i] = -1;
  while (1) {
    for (int m = 0; m < 16; m++) {
      mask[m]++;
      if (mask[m] == 6) {
        for (int mb = m; mb >= 0; mb--) mask[mb] = 0;
      } else break;
    }
    int match = test(mask, barcode, barcodeLength);
    if (match > 0) return match;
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

  int part1 = 0;

  char line[16];
  while(fgets(line, 16, fp)) {
    int barcodeLength = strcspn(line, "\r\n");
    part1 += getShortestPatternLength(line, barcodeLength);
  }
  fclose(fp);

  printf("Part 1: %d\n", part1);
}
