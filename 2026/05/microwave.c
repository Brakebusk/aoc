#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VALUE 10000

/* 
  Types:
  0: Append ([A])
  1: Mult ([*A])
  2: Divide ([/A])
  3: Replace ([A->B])
  4: Octal ([oct])
  5: Backspace ([bksp])
*/
struct key {
  char type;
  int a, b;
};

struct queueEntry {
  int value, depth;
};

int getOct(int v) {
  int oct = 0;
  int place = 1;
  while (v > 0) {
    oct += (v % 8) * place;
    v /= 8;
    place *= 10;
  }
  return oct;
}

int getReplaced(int v, int a, int b) {
  char digits[8] = {0};
  sprintf(digits, "%d", v);

  for (int i = 0; i < 8; i++) {
    if (digits[i] == a + '0') {
      digits[i] = b + '0';
    }
  }

  return atoi(digits);
}

int applyKey(int v, struct key key) {
  int result;
  switch (key.type) {
    case 0:
      result = v * 10 + key.a;
      break;
    case 1:
      result = v * key.a;
      break;
    case 2:
      if (key.a == 0) {
        printf("[ERROR] Cannot divide by zero\n");
        exit(EXIT_FAILURE);
      }
      result = v / key.a;
      break;
    case 3:
      result = getReplaced(v, key.a, key.b);
      break;
    case 4:
      result = getOct(v);
      break;
    case 5:
      result = v / 10;
      break;
    default:
      printf("[ERROR] Invalid key type '%d'\n", key.type);
      exit(EXIT_FAILURE);
  }

  if (result < 0) {
    printf("[ERROR] Evaluated number is negative '%d'\n", result);
    exit(EXIT_FAILURE);
  }
  return result >= MAX_VALUE ? v : result;
}

void search(char found[MAX_VALUE], struct key keys[16], int kc, int depthLimit) {
  struct queueEntry queue[MAX_VALUE];
  int head = 0, tail = 0;
  found[0] = 1;
  queue[tail++] = (struct queueEntry){ .value = 0, .depth = 0 };

  while (head < tail) {
    int value = queue[head].value;
    int depth = queue[head++].depth;
    if (depthLimit >= 0 && depth >= depthLimit) continue;

    for (int k = 0; k < kc; k++) {
      int next = applyKey(value, keys[k]);
      if (!found[next]) {
        found[next] = 1;
        queue[tail++] = (struct queueEntry){ .value = next, .depth = depth + 1 };
      }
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

  char line[64];
  fgets(line, 64, fp);
  fclose(fp);

  struct key keys[16];
  int keyCount = 0;

  char *token = 0;
  while ((token = strtok(token ? NULL : line, " "))) {
    char type = -1;
    int a = -1, b = -1;
    switch (token[1]) {
      case '*':
        type = 1;
        sscanf(token, "[*%d]", &a);
        break;
      case '/':
        type = 2;
        sscanf(token, "[/%d]", &a);
        break;
      case 'o':
        type = 4;
        break;
      case 'b':
        type = 5;
        break;
      default:
        type = token[2] == ']' ? 0 : 3;
        sscanf(token, "[%d->%d]", &a, &b);
    }

    keys[keyCount++] = (struct key){ .type = type, .a = a, .b = b };
  }

  char found[MAX_VALUE] = {0};
  search(found, keys, keyCount, 3);
  int part1 = 0;
  for (int i = 0; i < MAX_VALUE; i++) {
    if (found[i]) part1 += i;
  }
  printf("Part 1: %d\n", part1);

  memset(found, 0, MAX_VALUE);
  search(found, keys, keyCount, -1);
  int part2 = 0;
  for (int i = 0; i < MAX_VALUE; i++) {
    if (found[i]) part2 += i;
  }
  printf("Part 2: %d\n", part2);
}
