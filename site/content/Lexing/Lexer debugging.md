#breakthrough

> Related commits:
> 	bbd1f3c
> 	15c300e
> 	b30b50b
> 	baa4805
> 	b89ea18
> 	0f4618d
> 	730901e

- In lexical analysis, whitespace indicates the end of a “lexeme”.
- But what if there is no whitespace?

- Currently, my lexer does not account for that — it *uses* whitespace to imply where a lexeme ends.
- However, in a statement like: `void(int number)` there are multiple lexemes, some with and some withoust whitespace.

- So, the question becomes: **If whitespace is an unreliable indicator, how do you indicate when a lexeme ends?**

- - -

## Lexer output experimentation

- Context: 
	- I put some formatted printf statements at various points in the lexer to experiment with various tweaks. 
	- Below is an example: My code could not handle lexemes that were not separated with whitespace.

- Below is the lexing result when running `test.c` through it (**no whitespace**):
- **Code:**

![[Pasted image 20261207152156.png]]

- **Result:** 

![[Pasted image 20261207152057.png]]

- Compared to when all lexemes are neatly separated with **whitespace**…
- **Code:** 

![[Pasted image 20261207152113.png]]

- **Result:**

![[Pasted image 20261207152037.png]]

> This experiment confirms that my lexer is not correctly handling lexemes that are not separated by any whitespace. 
> 	*Note:* Assume that each value pair  `[value value]` is **one token**.


- - - 

# Handling tokens with no whitespace (i.e., most code lol)
## How do we know if an identifier (variable name) has ended?

- Refer to the first **Result** output above. Notice that `main(void)` are all lumped together into one token. In reality there are 4 tokens here.
- So: how does the lexer know that `main` is one token, and the next value `(` is **not part of `main`**?

- **Naive approach:** think of all the possible characters that could come after the identifier (i.e., variable name) that **are not part of it**.
	- ==On paper this seems, naive… But *is it?*== Coding convention is a thing, and perhaps there are only a couple of characters that could legally occur after a variable name…

### Compiler supporting expressions versus plainly incorrect code

- At a certain point, the compiler (lexer) is not the thing that is wrong. 
- You shouldn’t have to guard against all cases — if code isn’t following the convention that you set out, then it **SHOULD** fail to compile (or lex in this case). 
	- That is, you can only write a C function in certain number of ways, if they are not following those conventions, then you’ll get an error.
	- That is not a **problem with a compiler** at that stage. It is a **problem with the program being passed into it**.

- **Lesson:** if code isnt following defined convention, then an informative error should be given & lexing should ==fail gracefully==.
- **Lesson:** It is up to *you*, the compiler designer to **define** what incorrect code is.

## Solution: stop collecting characters the moment something *isnt* from a set of acceptable characters

- For instance, the moment a character isnt from the *defined set*, that is the end of that lexeme (and now token).

- To implement this, I need to know the difference between identifiers and keywords.

- **Lesson:** At the point in which that check is needed, keywords, identifiers, and constants are ==the same thing== — they are both just a collection of words or numbers (+ underscores too).
	- The moment that a keyword is defined as a keyword is when it gets picked up by one of my conditional statements! Same thing with constants.
	- Thus, the container that holds keywords/identifiers can terminate using the same condition for both cases.

- **Lesson:** the only way for a lexer to logically eliminate things that are the same format is through checking their composition. 
	- Once the keywords are taken care of, then the only remaining possibility is an identifier token!

- **Solution:** Add a new `isalnum` and check for `__` clause to temporary buffer.

```C
// search for keyword, identifiers
while(((ch = fgetc(input)) != EOF) &&
		(ch != ' ') &&
		((isalnum(ch)) || (ch == '_'))) {
	
	container[contLastByte - 1] = ch;
	contLastByte++;
}
```

