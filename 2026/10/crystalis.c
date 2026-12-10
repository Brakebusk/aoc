#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 100

struct pos {
  int r, c;
};

long long min(long long a, long long b) {
  return a > b ? b : a;
}

long long traverse(char maze[GRID_SIZE][GRID_SIZE], int r, int c) {
  if (maze[r][c] == 'S') return 0;
  maze[r][c] = 'x';
  
  long long l1 = (maze[r-1][c] == '.' || maze[r-1][c] == 'S') ? traverse(maze, r-1, c) : INT32_MAX;
  long long l2 = (maze[r][c+1] == '.' || maze[r][c+1] == 'S') ? traverse(maze, r, c+1) : INT32_MAX;
  long long l3 = (maze[r+1][c] == '.' || maze[r+1][c] == 'S') ? traverse(maze, r+1, c) : INT32_MAX;
  long long l4 = (maze[r][c-1] == '.' || maze[r][c-1] == 'S') ? traverse(maze, r, c-1) : INT32_MAX;

  long long shortest = min(min(l1, l2), min(l3, l4));
  return shortest == INT32_MAX ? INT32_MAX : 1 + shortest;
}

long long evaluateMaze(char maze[GRID_SIZE][GRID_SIZE], int width, int height) {
  long long totalMoves = 0;
  for (int r = 1; r < height - 1; r++) {
    for (int c = 1; c < width - 1; c++) {
      if (maze[r][c] == '@') {
        totalMoves += traverse(maze, r, c);
      }
    }
  }
  return totalMoves;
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

  char maze[GRID_SIZE][GRID_SIZE];
  int width = 0, height = 0;
  
  long long part1 = 1;

  char line[GRID_SIZE];
  while(fgets(line, GRID_SIZE, fp)) {
    int lineWidth = strlen(line);

    if (lineWidth == 1) {
      part1 *= evaluateMaze(maze, width, height);
      width = 0;
      height = 0;
    } else {
      if (!width) width = lineWidth - 1;
      memcpy(maze[height++], line, width);
    }
  }
  fclose(fp);
  part1 *= evaluateMaze(maze, width, height);

  printf("Part 1: %lld\n", part1);
}
