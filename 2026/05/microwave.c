#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VALUE 1024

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

int evaluate(struct key keys[3], int kc) {
  int v = 0;
  for (int k = 0; k < kc; k++) {
    struct key sk = keys[k];
    switch (sk.type) {
      case 0:
        v = v * 10 + sk.a;
        break;
      case 1:
        v *= sk.a;
        break;
      case 2:
        v /= sk.a;
        break;
      case 3:
        v = getReplaced(v, sk.a, sk.b);
        break;
      case 4:
        v = getOct(v);
        break;
      case 5:
        v /= 10;
        break;
      default:
        printf("[ERROR] Invalid key type '%d'\n", sk.type);
        exit(EXIT_FAILURE);
    }
  }

  if (v > MAX_VALUE) {
    printf("[ERROR] Evaluated number is too high '%d'\n", v);
    exit(EXIT_FAILURE);
  }
  return v;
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
    }
    if (type == 0) {
      sscanf(token, "[%d]", &a);
    } else if (type == 3) {
      sscanf(token, "[%d->%d]", &a, &b);
    }

    keys[keyCount++] = (struct key){ .type = type, .a = a, .b = b };
  }

  char found[MAX_VALUE];
  memset(found, 0, MAX_VALUE);

  struct key keySequence[3];
  for (int k1 = 0; k1 < keyCount; k1++) {
    memcpy(&keySequence[0], &keys[k1], sizeof(struct key));
    found[evaluate(keySequence, 1)] = 1;
    for (int k2 = 0; k2 < keyCount; k2++) {
      memcpy(&keySequence[1], &keys[k2], sizeof(struct key));
      found[evaluate(keySequence, 2)] = 1;
      for (int k3 = 0; k3 < keyCount; k3++) {
        memcpy(&keySequence[2], &keys[k3], sizeof(struct key));
        found[evaluate(keySequence, 3)] = 1;
      }
    }
  }

  int part1 = 0;
  for (int i = 0; i < MAX_VALUE; i++) {
    if (found[i]) part1 += i;
  }
  printf("Part 1: %d\n", part1);
}
