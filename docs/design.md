# Indexes

## Goal

Index binary prefixes under strict memory caps.

## Decision

Store 32-bit prefixes in a compressed binary radix tree. Split only at a differing bit or a new ancestor. Reserve space for both split nodes before publishing a parent pointer. Lookup retains the deepest matching value while skipping compressed runs.

## Constraints

Keys are unsigned integers in most-significant-bit order. Initialize the pool to zero. One slot is reserved as the null link. Updating a prefix replaces its value. Rebuilding is required to reclaim nodes.

## Verification

Compare longest-prefix results with a linear scan on generated keys and exercise a default route. Run [the checks](../checks.c) with `bash verify.sh`. The optional `bash benchmark.sh` measures the full verification cycle, including tool startup and compilation where applicable.
