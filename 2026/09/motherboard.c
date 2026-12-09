#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char resolveMatrix[2][2][2][2] = {
  {
    {
      {0, 0},
      {0, '7'}
    },
    {
      {0, '-'},
      {'F', 0}
    }
  },
  {
    {
      {0, 'J'},
      {'|', 0}
    },
    {
      {'L', 0},
      {0, 0}
    }
  }
};

char resolve(char grid[150][150], int gridSize, int r, int c, int liberal) {
  char top = 0, right = 0, bottom = 0, left = 0;
  if (r > 0 && (grid[r-1][c] == 'F' || grid[r-1][c] == '7' || grid[r-1][c] == '|' || (liberal && grid[r-1][c] == '.'))) top = 1;
  if (c < gridSize - 1 && (grid[r][c+1] == '7' || grid[r][c+1] == 'J' || grid[r][c+1] == '-' || (liberal && grid[r][c+1] == '.'))) right = 1;
  if (r < gridSize - 1 && (grid[r+1][c] == 'L' || grid[r+1][c] == 'J' || grid[r+1][c] == '|' || (liberal && grid[r+1][c] == '.'))) bottom = 1;
  if (c > 0 && (grid[r][c-1] == 'F' || grid[r][c-1] == 'L' || grid[r][c-1] == '-' || (liberal && grid[r][c-1] == '.'))) left = 1;

  if (top + right + bottom + left == 2) {
    return resolveMatrix[top][right][bottom][left];
  }
  return liberal ? grid[r][c] : resolve(grid, gridSize, r, c, 1);
}

long long getPrintTime(char grid[150][150], int r, int c) {
  long long baseTime;
  switch (grid[r][c]) {
    case '|':
      baseTime = 2;
      break;
    case '-':
      baseTime = 3;
      break;
    case 'F':
      baseTime = 5;
      break;
    case '7':
      baseTime = 7;
      break;
    case 'L':
      baseTime = 11;
      break;
    case 'J':
      baseTime = 13;
      break;
    default:
      return 0;
  }

  long long pFactor = 1 + r + 1000 * c;
  return baseTime * pFactor;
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

  char grid[150][150];
  int gridSize = 0;

  char line[150];
  int lc = 0;
  while(fgets(line, 150, fp)) {
    if (!gridSize) gridSize = strlen(line) - 1;
    memcpy(grid[lc++], line, gridSize);
  }
  fclose(fp);

  int foundResolveable = 1;
  while (foundResolveable) {
    foundResolveable = 0;

    for (int r = 0; r < gridSize; r++) {
      for (int c = 0; c < gridSize; c++) {
        if (grid[r][c] == '.') {
          grid[r][c] = resolve(grid, gridSize, r, c, 0);
          if (grid[r][c] != '.') foundResolveable = 1;
        }
      }
    }
  }

  long long part1 = 0;
  for (int r = 0; r < gridSize; r++) {
    for (int c = 0; c < gridSize; c++) {
      part1 += getPrintTime(grid, r, c);
    }
  }
  printf("Part 1: %lld\n", part1);
}
