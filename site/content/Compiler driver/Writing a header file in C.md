
## What is the point?

- The driver needs to call that function. To do that it needs to have that function declared somewhere.

## How does it work?

- `driver.c` includes a `.h` file which, after preprocessing, expands into a function declaration that sits above the code inside driver.c. 
- Now driver.c can call the declared function as if it were declared inside `driver.c`, (but it isnt, the header file is `#include`-ed, which is where the function is declared).
- At that point the function is declared. The linker is responsible for linking `driver.c` and `lexer.c`.
- This is the point in which the function inside `lexer.c` can be called inside `driver.c`.

