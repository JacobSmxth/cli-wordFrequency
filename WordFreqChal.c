#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Entry {
  struct Entry *next;
  char *key;
  int count;
} Entry;

typedef struct {
  Entry **shelves;
  int capacity;
  int size;
} HashTable;

Entry *make_entry(char *key) {
  Entry *newEntry = malloc(sizeof(Entry));
  newEntry->key = malloc(strlen(key) + 1);
  strcpy(newEntry->key, key);
  newEntry->count = 1;
  newEntry->next = NULL;

  return newEntry;
}

int hash(char *key, int capacity) {
  unsigned int sum = 0;
  for(int i = 0; key[i] != '\0'; i++) {
    sum = sum * 31 + key[i];
  }
  return sum % capacity;
}

HashTable *create_table(int capacity) {
  HashTable *table = malloc(sizeof(HashTable));
  if (table == NULL) {
    return NULL;
  }
  table->capacity = capacity;
  table->size = 0;
  table->shelves = malloc(capacity * sizeof(Entry*));
  if (table->shelves == NULL) {
    free(table);
    return NULL;
  }
  for(int i = 0; i < capacity; i++) {
    table->shelves[i] = NULL;
  }

  return table;
}

int insert(HashTable *table, char *key) {
  int shelfIdx = hash(key, table->capacity);



  Entry *current = table->shelves[shelfIdx];
  while (current != NULL) {
    if (strcmp(current->key, key) == 0) {
      current->count++;
      return current->count;
    }
    current = current->next;
  }

  Entry *newEntry = make_entry(key);

  newEntry->next = table->shelves[shelfIdx];
  table->shelves[shelfIdx] = newEntry;
  table->size++;
  return newEntry->count;
}

int get(HashTable *table, char *key) {
  int shelfIdx = hash(key, table->capacity);

  Entry *current = table->shelves[shelfIdx];
  while(current != NULL) {
    if (strcmp(current->key, key) == 0) {
      return current->count;
    }
    current = current->next;
  }

  return 0;
}

void selectionSort(Entry *arr[], int n) {

  for (int i = 0; i < n - 1; i++) {
    int min = i;
    for (int j = i+1; j < n; j++) {
      if(arr[j]->count < arr[min]->count) {
        min = j;
      }
    }
    if (min != i) {
      Entry *temp = arr[min];
      arr[min] = arr[i];
      arr[i] = temp;
    }
  }
}

void print_results(HashTable *table) {
  Entry *arr[table->size];
  int counter = 0;
  for(int i =0; i < table->capacity; i++) {
    Entry *current = table->shelves[i];
    while(current != NULL) {
      arr[counter] = current;
      counter++;
      current = current->next;
    }
  }

  selectionSort(arr, counter);

  int limit = counter < 10 ? 0: counter - 10;
  for(int i = counter-1; i >= limit; i--) {
    printf("%s - %d\n", arr[i]->key, arr[i]->count);
  }

}


void free_table(HashTable *table) {
  for(int i = 0; i < table->capacity; i++) {
    Entry *current = table->shelves[i];
    while(current != NULL) {
      Entry *tmp = current;
      current = current->next;
      free(tmp->key);
      free(tmp);
    }
  }
  free(table->shelves);
  free(table);
}

int main(int argc, char *argv[]) {
  HashTable *table = create_table(1000);
  if (table == NULL) {
    fprintf(stderr, "Error: Failed to create hash table.\n");
    free_table(table);
    return 1;
  }

  FILE *file = {0};

  if (argc <= 1) {
    fprintf(stderr, "Error: No file provided.\n");
    free_table(table);
    return 1;
  } else if (argc > 2) {
    fprintf(stderr, "Error: Too many args.\n");
    free_table(table);
    return 1;
  } else {
    file = fopen(argv[1], "r");
  }
  if (file == NULL) {
    perror("Error opening file");
    free_table(table);
    return 1;
  }

  char buff[50];

  while (fgets(buff, sizeof(buff), file)) {
    char *token = strtok(buff, " ,./?!'\";:\n");

    while(token != NULL) {
      for (int i = 0; token[i]; i++) {
        token[i] = tolower(token[i]);
      }
      insert(table, token);
      token = strtok(NULL, " ,./?!'\";:\n");
    }
  }

  fclose(file);
  print_results(table);
  free_table(table);
  return 0;
}
