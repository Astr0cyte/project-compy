
> **BNF:** Backus-Naur Form.
> **ASDL:** Zephyr Abstract Syntax Description Language

# BNF Background & interesting facts

- BNF is a **metasyntax**. A precise way to outline the rules of a language’s structure.
- It is context free, so it is a method of communicating complex ideas to another person using a common medium (kind of like mathematics).

- BNF is a practice of defining syntax of programming languages **and other formal languages**.

	- Thus, BNF is not necessarily limited to programming and computer science!
		- Google Search AI: Backus–Naur form (BNF) and its variants can be used outside general-purpose programming languages, mainly for other formal or structured languages, though it's usually a poor fit for messy everyday human speech.

	- Wikipedia even notes that the process of using rewriting rules to describe language structure dates back to ancient Indian Sanskrit (Panini). 
	- Apparently, the process of describing Sanskrit word structure **shares similarities** to using BNF to describe programming languages (*wow*).

- - - 
# C → BNF → ASDL
## C code

- The C code that the BNF/ASDL references:

```C
int main(void) {
	return 50;
}
```
> Here, my lexer converts this code into 10 tokens. This would be passed to the parser to be converted into an AST.

## BNF

- Written in plaintext.
- A notation for describing what a programming language looks like.
- The usual workflow is to read it and then write C code based on that definition. Its like a **recipe card**.

```BNF
test.c ::= <function>
<function> ::= "int" <id> "(" "void" ")" "{" <statement> "}"
<statement> ::= "return" <expression> ";"
<expression> ::= <int>
<id> ::= ? identifier token ?
<int> ::= ? constant token ?
```

- Based on the above example, the nesting naturally lends itself very well to a tree structure. 

## ASDL

- Programming language–neutral notation.
- Each line in the following ASDL example describes **how to build one type of AST node**:

```ASDL
program = Program(function_definition)
function_definition = Function(identifier name, statement body)
statement = Return(exp)
exp = Constant(int)
```


- - - 
# How do BNF and ASDL fit into the “syntax tree picture”?

- First, note that when transitioning from writing a lexer to writing a parser, you’d first (conceptually) convert your candidate C test file (the one you have lexed) to BNF. 
- Then, you’d convert from BNF to ASDL.

- But, theres another aspect to this: ==Concrete Syntax Trees versus Abstract Syntax Trees==.

	- **BNF** is used to define the **Concrete** Syntax Tree (CST).
	- **ASDL** is specifically designed to describe the structure of an **Abstract** Syntax Tree (AST) and similar compiler intermediate representations (IRs), independent of concrete source syntax.

## Where does the CST live? In a compiler, its *implicit!*

- In a compiler, the lexer hands the parser a flat stream of tokens.
- The lexer then builds an abstract syntax tree from this.
### If the CST is an intermediate step between the tokens and an AST, where does it live?

- **Tokens versus CST:** Tokens are the leaf pieces of a CST. A CST is the full nested shape of those tokens matching the rules outlined by the BNF. 

- The CST is **transient and implicit** in memory! It is stack-bound.
	- The CST is encoded in the parser's control flow and the call stack at runtime, while the AST is what persists in memory.

- While the AST is **persistent and explicit** in memory! It is heap-bound.

## When is a CST explicit?

- **Developer tools/environments**: 
	- Auto-formatting and IDE suggested fixes explicitly build a CST because they have to rewrite source text without accidentally deleting comments, indentation or blank lines.
	- Linters that warn you about errors before run/compiler time require a CST for checking style rules. Modern linters also offer “quick fixes” in VScode that automatically edit files to resolve warnings (the line between modern linters and formatters is heavily blurred).

- - - 
# Putting it together: 

- The CST and AST are the **two halves** of the parser!
	- CST is about how to read/consume tokens.
	- For a minimal compiler, AST is about how to write those read/consumed tokens into a structure that the code generator can understand (for assembly generation).
		- For a larger compiler, the AST gets passed through semantic analysis before a code generator sees it.

| Notation | Describes the…       | Used for…                                                                          | TLDR      |
| -------- | -------------------- | ---------------------------------------------------------------------------------- | --------- |
| BNF      | Concrete syntax tree | Reading tokens into the parser.                                                    | Read in   |
| ASDL     | Abstract syntax tree | Writing the consumed tokens into a tree data structure (passed out of the parser). | Write out |
> The irony: 
> 
> Concrete Syntax Tree — *abstract/implicit* (only exists as a temporary runtime control flow)
> Abstract Syntax Tree — *concrete/explicit* (the C structs sitting in heap memory).

- **Next is putting this into code: [[Moving from BNF to an AST]]**

