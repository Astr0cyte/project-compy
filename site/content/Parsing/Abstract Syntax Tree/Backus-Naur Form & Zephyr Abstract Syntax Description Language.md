
## BNF: 

- Written in plaintext.
- A notation for describing what a programming language looks like.
- The usual workflow is to read it and then write C code based on that definition. Its like a **recipe card**.


## ASDL: 

- Programming language–neutral notation.
- Each line in the following ASDL example describes **how to build one type of AST node**:

```
program = Program(function_definition)
function_definition = Function(identifier name, statement body)
statement = Return(exp)
exp = Constant(int)
```


