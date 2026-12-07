#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_LENGTH 1024

struct location {
  char id[8];
  int x, y;
};

struct queueEntry {
  char locationDefinition[64];
};

struct queue {
  struct queueEntry items[MAX_QUEUE_LENGTH];
  int front, rear, length;
};

void queuePush(struct queue *q, struct queueEntry item) {
  if (q->length >= MAX_QUEUE_LENGTH) {
    printf("Queue overflow!\n");
    exit(EXIT_FAILURE);
  }
  q->items[q->rear] = item;
  q->rear = (q->rear + 1) % MAX_QUEUE_LENGTH;
  q->length++;
}

struct queueEntry queueGet(struct queue *q) {
  if (q->length <= 0) {
    printf("Queue underflow!\n");
    exit(EXIT_FAILURE);
  }
  struct queueEntry item =  q->items[q->front];
  q->front = (q->front + 1) % MAX_QUEUE_LENGTH;
  q->length--;
  return item;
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

  struct queue *q = malloc(sizeof(struct queue));
  q->front = 0;
  q->rear = 0;
  q->length = 0;
  
  char line[64];
  while(fgets(line, 64, fp)) {
    struct queueEntry newEntry;
    strcpy(newEntry.locationDefinition, line);
    queuePush(q, newEntry);
  }
  fclose(fp);

  struct location locations[1024];
  int locationCount = 0;

  while (q->length) {
    struct queueEntry entry = queueGet(q);
    
    char definition[64];
    strcpy(definition, entry.locationDefinition);
    
    char *token = strtok(definition, " ");
    char id[8] = {0};
    strcpy(id, token);
    token = strtok(NULL, " ");
    token = strtok(NULL, " ");

    if (strcmp(token, "at") == 0) {
      int x, y;
      token = strtok(NULL, ",");
      x = atoi(token);
      token = strtok(NULL, "\n");
      y = atoi(token);
      strcpy(locations[locationCount].id, id);
      locations[locationCount].x = x;
      locations[locationCount].y = y;
      locationCount++;
      if (strcmp(id, "SHOVEL") == 0) break;
    } else if (strcmp(token, "between") == 0) {
      char idA[8] = {0};
      char idB[8] = {0};
      token = strtok(NULL, " ");
      strcpy(idA, token);
      token = strtok(NULL, " ");
      token = strtok(NULL, " \n");
      strcpy(idB, token);

      int foundA = -1;
      int foundB = -1;
      for (int l = 0; l < locationCount && !(foundA > -1 && foundB > -1); l++) {
        if (strcmp(locations[l].id, idA) == 0) {
          foundA = l;
        } else if (strcmp(locations[l].id, idB) == 0) {
          foundB = l;
        }
      }

      if (foundA > -1 && foundB > -1) {
        strcpy(locations[locationCount].id, id);
        int aX = locations[foundA].x, 
            aY = locations[foundA].y, 
            bX = locations[foundB].x, 
            bY = locations[foundB].y;

        locations[locationCount].x = (aX + bX) / 2;
        locations[locationCount].y = (aY + bY) / 2;
        
        locationCount++;
        if (strcmp(id, "SHOVEL") == 0) break;
      } else {
        queuePush(q, entry);
      }
    } else {
      int dx, dy;
      sscanf(token, "%d,%d", &dx, &dy);
      token = strtok(NULL, " ");
      token = strtok(NULL, " \n");
      
      char otherId[8] = {0};
      strcpy(otherId, token);

      int foundOther = -1;
      for (int l = 0; l < locationCount; l++) {
        if (strcmp(locations[l].id, otherId) == 0) {
          foundOther = l;
          break;
        }
      }
      
      if (foundOther > -1) {
        strcpy(locations[locationCount].id, id);
        locations[locationCount].x = locations[foundOther].x + dx;
        locations[locationCount].y = locations[foundOther].y + dy;
        locationCount++;
        if (strcmp(id, "SHOVEL") == 0) break;
      } else {
        queuePush(q, entry);
      }
    }
  }

  for (int l = 0; l < locationCount; l++) {
    if (strcmp(locations[l].id, "SHOVEL") == 0) {
      printf("Part 1: %d,%d\n", locations[l].x, locations[l].y);
      break;
    }
  }
}
