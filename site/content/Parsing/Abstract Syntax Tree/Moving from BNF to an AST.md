
- **Start** (grammar; BNF): 
```
test.c ::= <function>
<function> ::= "int" <id> "(" "void" ")" "{" <statement> "}"
<statement> ::= "return" <expression> ";"
<expression> ::= <int>
<id> ::= ? identifier lexeme ?
<int> ::= ? constant lexeme ?
```

- Currently, I am working with 10 tokens, based on Chapter 1 of Writing a C Compiler (Nora Sandler).
- Based on the order of appearance in the above BNF grammar, the 10 tokens that my lexer currently supports are: 

| Tokens                     |
| -------------------------- |
| int                        |
| (                          |
| void                       |
| )                          |
| {                          |
| }                          |
| return                     |
| ;                          |
| identifier lexeme (“main”) |
| constant lexeme (“50”)     |
# Sketching out the parser & creating AST methods

> See commit:  [4c9388c](https://github.com/Astr0cyte/project-compy/commit/4c9388cd48262e21db7fe989c0489d2781792031)

## The workflow of responsibilities when moving from lexing to parsing

| File       | Role                                                                                                                                           |
| ---------- | ---------------------------------------------------------------------------------------------------------------------------------------------- |
| `lexer.c`  | Defines Token/TokenType. `lex()` function accepts an inputted file to be converted into tokens and written into TokenBuffer.                   |
| `driver.c` | Uses `lexer.h` to accept TokenBuffer from lexer and pass it into the parser.                                                                   |
| `ast.c`    | Defines AST and operations on it.                                                                                                              |
| `parser.c` | Uses `lexer.h` to accept the TokenBuffer from the driver. Reads (consumes) tokens → writes them into an AST data structure defined in `ast.h`. |

## `parser.c` 

- Should this file perform a traversal to consume tokens?
	- If so — what kind of traversal? In-order?
- Yes it should (*duh*) — recursive descent parsing!

### Recursive descent parsing

- Start symbol: Program struct node.
- One function per non-terminal.
- Grammar: remove left recursion.
- Syntax errors: reported when input does not match expected production (i.e., predefined recursive pattern?)

### Proposed grammar in a table by Geeks For Geeks

![[Pasted image 20261228112119.png]]

> Credit: https://www.geeksforgeeks.org/compiler-design/recursive-descent-parser/

### Adapting this table to my ASDL grammar

```
program = Program(function_definition)
function_definition = Function(identifier name, statement body)
statement = Return(exp)
exp = Constant(int)
```

| Function            | Grammar rule (in words)                                        |
| ------------------- | -------------------------------------------------------------- |
| program             | Creates a program node. Parses a function.                     |
| function_definition | Creates a function node. Parses an identifier and a statement. |
| statement           | Creates a statement node. Returns an expression                |
| expression          | Creates an expression node. Returns a constant.                |
> In hindsight, the creation of a node had to be completed following recursion, during the unwinding of the stack. Thus, this table is merely descriptive and doesn’t account for the fact that recursion is required.

- **One parse function per non-terminal.** My BNF has four non-terminals (program, function, statement, expression), so my parser will have four parse functions.

- - -

# Writing the recursive descent parser

> See commit: [8bf1967](https://github.com/Astr0cyte/project-compy/commit/8bf196704be09d05bebb904f0db65269784895cd)

## An interesting observation

```C
typedef struct { char *name; int length; } Identifier;
typedef struct { int number; } Int;
typedef struct { Int *value; } Expression;
typedef struct { Expression *exp; } Statement;
typedef struct { Identifier *name; Statement *body; } Function;
typedef struct { Function *function; } Program;
```

- In my current implementation, `Function` and `Expression` are the only two node types that are **parents** of leaf nodes (i.e., terminals).
	- `Function` is the parent of `Identifier` (and also one non-terminal `Statement`).
	- `Expression` is the parent of `Int`.

- The leaf nodes above are `name`, `length`, and `number`.

### My first observed invariant

- I underestimated the importance of the observation above!
- **Invariant:** Parent nodes that have at least ONE child that is a leaf node must save a local copy of payload data from the token buffer to create a Node there and then.

## Additional observations: token checks during stack unwinding

- Google AI Mode (Gemini 4 Hydrogen) made a suggestion regarding boundaries of token ownership:
	- Move the `;` check out of `parse_expression` into `parse_statement` (after `parse_expression` returns), move the `}` check out of `parse_expression` into `parse_function` (after `parse_statement` returns), and increment the cursor after consuming `}`.

- However, since I am doing bottom-up tree construction:
	- Doing syntax checks **after** reaching the base case means that the AST is being built on the way back up during stack unwinding.
	- If a syntax check fails while the AST is being built, this means the AST remains partially-built in memory when I return `NULL`.
	- This is a **memory leak** source. Thus, syntax checks **after** recursion must also perform an additional role of freeing memory.
		- ==BUT, this has to be done recursively==! (*see below*)

> **Thus the workflow is (roughly):** recurse down → base case → build node and recursively return (repeat for each level) → syntax check (at one of those levels) → fail syntax check → recurse back down → base case → free node from memory and recursively return (repeat for each level) → return `NULL` within that failed syntax check.

- - -

# Recursively freeing memory
*plus some bugfixes*

> See commit: [7d67283](https://github.com/Astr0cyte/project-compy/commit/7d67283d5b8b190adba9e5c5e70edf5314e43042)

## Bugfixes (some advice from Gemini 4 Hydrogen)

- **Cursor precedence:** write `(*cursor)++`, not `*cursor++`, when you want to bump the value rather than the pointer.
- **Extra `&`:** `cursor` is already a pointer inside the `parse_*` functions, so pass it as is. Keep `&` only at the top-level call.
- **`parse_function` return type:** change `Statement *` to `Function *`.
- **Bare `return;`:** use `return NULL;` on error paths, and check child calls for `NULL`.
- **Constant conversion:** `lexeme` is a string, so convert it to an `int` with `strtol` (or `atoi`) before calling `createIntNode`.
- **Check ownership:** `parse_statement` checks `;` after `parse_expression` returns, and `parse_function` checks `}` after `parse_statement` returns, then advances the cursor.
- **Trailing tokens:** after `parse_function` returns, `parse_program` checks for `TOK_EOB`.
- **Typo:** the `TOK_OPEN_BRACE` error message prints `'}'` and should print `'{'`.

> Note: the **Check ownership (of tokens)** was what caused me to start thinking about recursively freeing memory.

## Reminder to myself: what is my equivalent of `node.left`/`node.right`?

- In my implementation, there is **no single universal Node type** (doing this would have required tagged unions and other funky stuff that is a little challenging for me right now — perhaps a future implementation could do this).

	- Thus, instead of a reference to **node.next**, each node references the next node type.
	- E.g., `Expression` nodes hold a reference to `Int` nodes.
	- Doing it this way actually has a neat benefit: **type checking**. 
		- For instance: by defining what node type `Expression` can accept as a parameter (for now, in my implementation, that is `Int` only), ==type checking enforces rules for which nodes are allowed to be connected to other nodes==!

## Post-order traversal is required

| **Post-order** | Left, Right, **Root** | `2 3 1` | Safely `free()`-ing nodes from bottom-up, or evaluating AST math expressions. |
| -------------- | --------------------- | ------- | ----------------------------------------------------------------------------- |
- I.e., you can only free the root node once you have cleaned up the left and right children.

## Additional observation about my first invariant

> Reminder: Parent nodes that have at least ONE child that is a leaf node must save a local copy of payload data from the token buffer to create a Node there and then.

- In hindsight, **the reverse is also true**! Parent notes that have at least ONE child that is a leaf node must free the child node they created from memory during cleanup.
	- Those parents are **directly responsible** for those children (in creation and destruction — luckily for real humans thats where the analogy ends).

## Design decision: consolidating syntax checks

- Currently, each syntax check is carried out through an `if` statement per checked token. At the scale of my current compiler, it is not worth refactoring these repeated `if` statements into a helper function.

- Consolidating the syntax checks into a universal helper will be worth re-visiting when:
	- The grammar grows.
	- And/or I want richer error messages.



