#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char waypoints[] = {'r','o','y','g','b','v'};

int mod(int a, int b) {
  return (a % b + b) % b;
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

  char line[2048];
  fgets(line, 2048, fp);
  fclose(fp);

  
  int pathLength = strlen(line);
  int pos = 0;
  int counts[] = {0, 0, 0, 0, 0, 0};
  
  for (int i = 0; i < pathLength; i++) {
    char next = line[i];
    
    while (waypoints[++pos % 6] != next) {}
    counts[pos % 6]++;
  }
  
  printf("Part 1: %d\n", pos);


  int part2 = counts[0] * 6;
  int prev = 0;
  pos = 0;
  while (--pos > -6) {
    while (counts[mod(pos, 6)] == 0) pos--;
    if (pos == -6) break;
    part2 += (counts[mod(pos, 6)] - 1) * 6 + (6 - abs(prev - pos));
    prev = pos;
  }

  printf("Part 2: %d\n", part2);
}
