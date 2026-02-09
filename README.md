# c_alloc
A simple lib wrapping around malloc. Mostly useful for projects where only malloc is authorized.

## Features :
- Extra type safety for cross-platform compatibility
- Malloc auto-retries in case of fail.
- Initialization of allocated bits to 0, following stdlib calloc.
- Keeps track of allocated addresses through resizeable array.
- Prevents double frees and includes tools to prevent dangling pointers.
- Array reallocation function.
- Togglable debug boolean to print debug statements during runtime.