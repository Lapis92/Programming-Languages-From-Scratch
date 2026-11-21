#include "vm.h"
#include "object.h"
#include "table.h"
#include "value.h"

#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#define N 100000

static double now(void) {
  return (double)clock() / CLOCKS_PER_SEC;
}

static ObjString** makeKeys(const char* prefix) {
  ObjString** keys = malloc(sizeof(ObjString*) * N);
  char buffer[64];

  for (int i = 0; i < N; i++) {
    snprintf(buffer, sizeof(buffer), "%s%d", prefix, i);
    keys[i] = copyString(buffer, (int)strlen(buffer));
  }

  return keys;
}

static void benchmarkInsertLookup(void) {
  Table table;
  initTable(&table);

  ObjString** keys = makeKeys("key");
  double start = now();

  for (int i = 0; i < N; i++) {
    tableSet(&table, OBJ_VAL(keys[i]), NUMBER_VAL(i));
  }

  Value value;
  volatile double checksum = 0;

  for (int i = 0; i < N; i++) {
    if (tableGet(&table, OBJ_VAL(keys[i]), &value)) {
      checksum += AS_NUMBER(value);
    }
  }

  printf("insert/lookup: %.3f seconds\n", now() - start);

  free(keys);
  freeTable(&table);
}

static void benchmarkFailedLookups(void) {
  Table table;
  initTable(&table);

  ObjString** keys = makeKeys("existing");
  ObjString** missing = makeKeys("missing");

  for (int i = 0; i < N; i++) {
    tableSet(&table, OBJ_VAL(keys[i]), NIL_VAL);
  }

  double start = now();
  Value value;
  volatile int misses = 0;

  for (int i = 0; i < N; i++) {
    if (!tableGet(&table, OBJ_VAL(missing[i]), &value)) {
      misses++;
    }
  }

  printf("failed lookups: %.3f seconds\n", now() - start);

  free(keys);
  free(missing);
  freeTable(&table);
}

static void benchmarkDeletion(void) {
  Table table;
  initTable(&table);

  ObjString** keys = makeKeys("delete");

  for (int i = 0; i < N; i++) {
    tableSet(&table, OBJ_VAL(keys[i]), NIL_VAL);
  }

  double start = now();

  for (int i = 0; i < N; i += 2) {
    tableDelete(&table, OBJ_VAL(keys[i]));
  }

  Value value;
  volatile int found = 0;

  for (int i = 1; i < N; i += 2) {
    if (tableGet(&table, OBJ_VAL(keys[i]), &value)) {
      found++;
    }
  }

  printf("deletion/tombstones: %.3f seconds\n", now() - start);

  free(keys);
  freeTable(&table);
}

static void benchmarkResizing(void) {
  Table table;
  initTable(&table);

  ObjString** keys = makeKeys("resize");

  double start = now();

  for (int i = 0; i < N; i++) {
    tableSet(&table, OBJ_VAL(keys[i]), NIL_VAL);
  }

  printf("resizing: %.3f seconds, final capacity: %d\n",
         now() - start, table.capacity);

  free(keys);
  freeTable(&table);
}

void runBenchmarks(void) {
  initVM();

  benchmarkInsertLookup();
  benchmarkFailedLookups();
  benchmarkDeletion();
  benchmarkResizing();

  freeVM();
}

