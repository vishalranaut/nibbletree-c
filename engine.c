#include "engine.h"
#include <string.h>
static uint32_t mask(unsigned n) { return n ? UINT32_MAX << (32 - n) : 0; }
static unsigned bit(uint32_t k, unsigned i) { return (k >> (31 - i)) & 1u; }
static unsigned add(Tree *t, uint32_t key, unsigned n, int v, bool valid) {
  unsigned idx = ++t->used;
  t->nodes[idx] = (Node){key & mask(n), n, {0, 0}, v, valid};
  return idx;
}
bool insert(Tree *t, uint32_t k, unsigned len, int v) {
  if (len > 32)
    return false;
  unsigned *slot = &t->root;
  while (*slot) {
    Node *cur = &t->nodes[*slot];
    unsigned n = 0;
    while (n < len && n < cur->len && bit(k, n) == bit(cur->key, n))
      n++;
    if (n < cur->len) {
      unsigned count = (n == len) ? 1 : 2;
      if (t->used + count >= CAP)
        return false;
      unsigned parent = add(t, k, n, v, n == len);
      t->nodes[parent].child[bit(cur->key, n)] = *slot;
      if (n < len) {
        unsigned leaf = add(t, k, len, v, true);
        t->nodes[parent].child[bit(k, n)] = leaf;
      }
      *slot = parent;
      return true;
    }
    if (len == n) {
      cur->valid = true;
      cur->value = v;
      return true;
    }
    slot = &cur->child[bit(k, n)];
  }
  if (t->used + 1 >= CAP)
    return false;
  *slot = add(t, k, len, v, true);
  return true;
}
bool lookup(const Tree *t, uint32_t k, int *out) {
  if (!out)
    return false;
  bool match = false;
  unsigned i = t->root;
  while (i) {
    const Node *n = &t->nodes[i];
    if ((k & mask(n->len)) != n->key)
      break;
    if (n->valid) {
      match = true;
      *out = n->value;
    }
    if (n->len == 32)
      break;
    i = n->child[bit(k, n->len)];
  }
  return match;
}
