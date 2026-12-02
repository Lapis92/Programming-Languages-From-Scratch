#include <stddef.h>
#include <stdio.h>
#include "object.h"

int main(void) {
  printf("sizeof(Obj)       = %zu bytes\n", sizeof(Obj));
  printf("sizeof(type)      = %zu bytes\n", sizeof(((Obj*)0)->type));
  printf("sizeof(isMarked)   = %zu bytes\n", sizeof(((Obj*)0)->isMarked));
  printf("sizeof(next)       = %zu bytes\n", sizeof(((Obj*)0)->next));

  printf("offset(type)       = %zu\n", offsetof(Obj, type));
  printf("offset(isMarked)   = %zu\n", offsetof(Obj, isMarked));
  printf("offset(next)       = %zu\n", offsetof(Obj, next));

  return 0;
}