#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
enum { CAP = 512 };
typedef struct {
  uint32_t key;
  unsigned len, child[2];
  int value;
  bool valid;
} Node;
typedef struct {
  Node nodes[CAP];
  unsigned root, used;
} Tree;
bool insert(Tree *, uint32_t, unsigned, int);
bool lookup(const Tree *, uint32_t, int *);
