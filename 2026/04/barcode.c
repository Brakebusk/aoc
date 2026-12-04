#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char colors[] = {'r','o','y','g','b','v','?'};

int findShortestPattern(char possiblePatternMasks[25000][6], int barcodeLength) {
  for (int len = 1; len <= barcodeLength; len++) {
    int slot;
    for (slot = 0; slot < len; slot++) {
      int c;
      for (c = 0; c < 6; c++) {
        int i = slot;
        while (i < barcodeLength && possiblePatternMasks[i][c]) {
          i += len;
        }
        if (i >= barcodeLength) break;
      }
      if (c == 6) break;
    }
    if (slot == len) return len;
  }
  return 0;
}

int getShortestPatternLength(char barcode[25000], int barcodeLength) {
  char possiblePatternMasks[25000][6];
  memset(possiblePatternMasks, 0, 25000 * 6);
  
  for (int ml = 0; ml < barcodeLength; ml++) {
    if (barcode[ml] == '?') {
      memset(possiblePatternMasks[ml], 1, 6);
    } else {
      for (int c = 0; c < 6; c++) {
        if (barcode[ml] == colors[c]) {
          possiblePatternMasks[ml][c] = 1;
          break;
        }
      }
    }
  }
  return findShortestPattern(possiblePatternMasks, barcodeLength);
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
  char megaBarcode[25000];
  int mbl = 0;
  while(fgets(line, 16, fp)) {
    int barcodeLength = strcspn(line, "\r\n");
    part1 += getShortestPatternLength(line, barcodeLength);
    memcpy(&megaBarcode[mbl], line, barcodeLength);
    mbl += barcodeLength;
  }
  fclose(fp);

  printf("Part 1: %d\n", part1);
  printf("Part 2: %d\n", getShortestPatternLength(megaBarcode, mbl));
}
