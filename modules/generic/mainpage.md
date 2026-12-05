# Generic Library Documentation

This is the generic library for the pilot engine.

## Interface Design

To maintain a coherent and structured library, several aspects of the
interface are discussed here.

### Data Structures

- Null pointers are the default for building data structures.
- Type definitions are avoided when possible. Their use must remain limited to
  abstract data types IF AND ONLY IF NECESSARY. Exceptionally, a typedef to a
  member pointer is allowed.
- The library only ensures the proper management of memory allocated by the
  library, not by the user.
- When deleting data from any structure, the user shall receive the memory
  address of the data so they can handle it.
- Keep data structures simple.
- Use asserts when possible and the addition of them holds meaning
