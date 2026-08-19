# Vector Index Contract

## Dimension

- The index has a fixed dimension determined at construction.
- Dimension 0 is invalid.
- Inserted vectors must match the index dimension.
- Query vectors must match the index dimension.

## Duplicate IDs

- Inserting an existing ID updates its vector.

## Removal

- If the ID exists, remove it and return `true`.
- If the ID does not exist, do not modify the index and return `false`.

## Search

- If `k` is greater than the number of stored vectors, return all stored vectors.
- If `k` is 0, return an empty list of search results.