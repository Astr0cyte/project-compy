
**Design A: the driver runs each stage itself**

1. **Read the command line:** get the filename and the flag, if there is one.
2. **Build filenames:** make the `.i`, `.s` and executable names from the input name.
3. **Preprocess:** run `gcc -E -P file.c -o file.i` and check that it succeeded.
4. **Read the input:** load `file.i` into memory as text.
5. **Lexer:** pass it the text and get tokens back.
    - If `--lex`, stop here.
6. **Parser:** pass it the tokens and get a syntax tree back.
    - If `--parse`, stop here.
7. **Assembly generation:** pass it the syntax tree and get assembly back as data.
    - If `--codegen`, stop here.
8. **Code emission:** pass it the assembly, and it writes `file.s`.
    - If `-S`, stop here.
9. **Assemble and link:** run `gcc file.s -o file`.
10. **Clean up and exit:** delete the intermediate files and return 0 for success or non-zero for failure.

At any step, if something fails, the driver stops and exits with a non-zero status.

**Design choices still yours:**

- How each stage reports failure to the driver.
- How you represent the flag internally, for example by comparing strings each time or converting it to an enum once.
- When to delete the intermediate files: as soon as they've been used, or all at the end.


