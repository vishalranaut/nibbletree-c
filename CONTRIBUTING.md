# Contributing

Run `bash verify.sh` before proposing changes. Include a minimal reproducer for each behavioral fix. Update [checks.c](checks.c) and describe the effect on memory use and running time.

Keys are unsigned integers in most-significant-bit order. Initialize the pool to zero. One slot is reserved as the null link. Updating a prefix replaces its value. Rebuilding is required to reclaim nodes.
