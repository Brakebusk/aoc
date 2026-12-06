#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct light {
  int id;
  int connections[4];
  int connectionCount;
};

int addLightConnections(struct light lights[2048], int lightCount, int id, int connections[3], int connectionCount) {
  int newLightCount = lightCount;

  int index = -1;
  for (int l = 0; l < newLightCount; l++) {
    if (lights[l].id == id) {
      index = l;
      break;
    }
  }

  if (index == -1) {
    index = newLightCount++;
    lights[index].id = id;
  }

  memcpy(&lights[index].connections[lights[index].connectionCount], connections, sizeof(int) * connectionCount);
  lights[index].connectionCount += connectionCount;

  return newLightCount;
}

int findLight(struct light lights[2048], int lightCount, int id) {
  for (int i = 0; i < lightCount; i++) {
    if (lights[i].id == id) return i;
  }
  return -1;
}

void untangle(struct light lights[2048], int lightCount, int grid[64][64]) {
  int width = -1;
  for (int col = 2; col; col++) {
    for (int prevCon = 0; prevCon < lights[grid[0][col - 1]].connectionCount; prevCon++) {
      int conIndex = findLight(lights, lightCount, lights[grid[0][col - 1]].connections[prevCon]);
      if (lights[conIndex].connectionCount <= 3 && conIndex != grid[0][col - 2]) {
        grid[0][col] = conIndex;
        break;
      }
    }
    if (lights[grid[0][col]].connectionCount == 2) {
      width = col + 1;
      break;
    }
  }

  int height = -1;
  for (int row = 2; row; row++) {
    for (int prevCon = 0; prevCon < lights[grid[row - 1][0]].connectionCount; prevCon++) {
      int conIndex = findLight(lights, lightCount, lights[grid[row - 1][0]].connections[prevCon]);
      if (lights[conIndex].connectionCount <= 3 && conIndex != grid[row - 2][0]) {
        grid[row][0] = conIndex;
        break;
      }
    }
    if (lights[grid[row][0]].connectionCount == 2) {
      height = row + 1;
      break;
    }
  }
  
  for (int row = 1; row < height; row++) {
    for (int col = 1; col < width; col++) {
      int leftIndex = grid[row][col - 1];
      int overIndex = grid[row - 1][col];

      int commonId = -1;
      for (int cl = 0; cl < lights[leftIndex].connectionCount; cl++) {
        if (commonId > -1) break;
        for (int ct = 0; ct < lights[overIndex].connectionCount; ct++) {
          if (lights[leftIndex].connections[cl] == lights[overIndex].connections[ct] && lights[leftIndex].connections[cl] != lights[grid[row - 1][col - 1]].id) {
            commonId = lights[leftIndex].connections[cl];
            break;
          }
        }
      }

      if (commonId == -1) {
        printf("[ERROR] Could not find common id at row %d col %d\n", row, col);
        exit(EXIT_FAILURE);
      }

      grid[row][col] = findLight(lights, lightCount, commonId);
    }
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

  struct light lights[2048];
  memset(lights, 0, sizeof(struct light) * 2048);
  int lightCount = 0;

  char line[32];
  while(fgets(line, 32, fp)) {
    char *token = strtok(line, "-");

    int id = atoi(token);
    int connections[4];
    int connectionCount = 0;

    while ((token = strtok(NULL, ","))) {
      connections[connectionCount++] = atoi(token);
    }

    lightCount = addLightConnections(lights, lightCount, id, connections, connectionCount);

    int selfConnection[4];
    selfConnection[0] = id;
    for (int c = 0; c < connectionCount; c++) {
      lightCount = addLightConnections(lights, lightCount, connections[c], selfConnection, 1);
    }
  }
  fclose(fp);

  int cornerIndex;
  for (int i = 0; i < lightCount; i++) {
    if (lights[i].connectionCount == 2) {
      cornerIndex = i;
      break;
    }
  }

  int grid[64][64];
  for (int r = 0; r < 64; r++) {
    for (int c = 0; c < 64; c++) grid[r][c] = -1;
  }
  grid[0][0] = cornerIndex;
  grid[0][1] = findLight(lights, lightCount, lights[cornerIndex].connections[0]);
  grid[1][0] = findLight(lights, lightCount, lights[cornerIndex].connections[1]);
  untangle(lights, lightCount, grid);

  int width = 0;
  while (1) {
    if (grid[0][++width] == -1) break;
  }
  int height = 0;
  while (1) {
    if (grid[++height][0] == -1) break;
  }
  printf("Part 1: %d\n", lights[grid[height / 2][width / 2]].id);
}
