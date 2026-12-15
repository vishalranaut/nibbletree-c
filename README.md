# nibbletree-c

Index binary prefixes under strict memory caps.

Store 32-bit prefixes in a compressed binary radix tree. Split only at a differing bit or a new ancestor. Reserve space for both split nodes before publishing a parent pointer. Lookup retains the deepest matching value while skipping compressed runs.

## Run the checks

Use GCC with C17 on Linux with address and undefined behavior sanitizers. From the repository root run the same checks as CI.

```sh
bash verify.sh
```

## Executable example

[Source](engine.c) · [Full test suite](checks.c) · [Design decision](docs/design.md)

Compare longest-prefix results with a linear scan on generated keys and exercise a default route. The following example is the full contents of `checks.c`.

```c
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
  return 0;
}
```

## Limits

Keys are unsigned integers in most-significant-bit order. Initialize the pool to zero. One slot is reserved as the null link. Updating a prefix replaces its value. Rebuilding is required to reclaim nodes.

## Further work

Freeze indexes on disk. See [contribution notes](CONTRIBUTING.md) and [license](LICENSE).
