#include "engine.h"
#include <assert.h>
#include <string.h>
int main() {
  Tree t = {0};
  int result;
  assert(!lookup(&t, 4, &result));
  assert(insert(&t, 0, 0, -1));
  uint32_t seed = 77, k[200];
  unsigned lengths[200];
  for (int i = 0; i < 200; i++) {
    seed = seed * 1664525u + 1013904223u;
    k[i] = seed;
    lengths[i] = 1 + (seed % 32);
    assert(insert(&t, k[i], lengths[i], i));
  }
  for (int j = 0; j < 5000; j++) {
    seed = seed * 1664525u + 1013904223u;
    uint32_t q = j < 200 ? k[j] : seed;
    int ref = -1;
    unsigned best = 0;
    for (int i = 0; i < 200; i++)
      if (lengths[i] >= best &&
          (q >> (32 - lengths[i])) == (k[i] >> (32 - lengths[i]))) {
        ref = i;
        best = lengths[i];
      }
    assert(lookup(&t, q, &result) && ref == result);
  }
  for (unsigned i = 0; i < 1000; i++) {
    Tree prior = t;
    if (!insert(&t, i, 32, i)) {
      assert(memcmp(&prior, &t, sizeof t) == 0);
      break;
    }
  }
  assert(!insert(&t, 0, 33, 8));

  // Insert an ancestor of an existing leaf, then replace it using
  // different host bits. Replacement must not consume another slot.
  Tree sub = {0};
  assert(insert(&sub, 0x80000001u, 32, 11));
  assert(insert(&sub, 0x80000000u, 1, 22));
  unsigned used = sub.used;
  assert(insert(&sub, UINT32_MAX, 1, 33) && sub.used == used);
  assert(lookup(&sub, 0x80000001u, &result) && result == 11);
  assert(lookup(&sub, UINT32_MAX, &result) && result == 33);
  assert(!lookup(&sub, 0x7fffffffu, &result));
  assert(!lookup(&sub, UINT32_MAX, NULL));
  return 0;
}
