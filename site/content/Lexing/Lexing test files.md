
> Related commits: 
> 	2c3bf33

- There are plenty of test files to look through that Nora has written.
- Test file 1:

``` C
int main(void) {
	return 0@1;
}
```

- Here, `@` is an invalid token. In fact, Nora notes that `@` does not appear in any C tokens “except inside string or character literals”.

- **How should I handle this?**
	- First, string/character literals are not being handled by my lexer at this stage. Therefore, I dont need to worry about them yet.
	- Then, I could handle `@` in two ways:
		- **Allowlist:** Establishing that `@` is not a valid member of the set (Here, **set** is used in a mathematical sense: it is the collection of **valid** characters a lexer could encounter).
		- **Denylist:** Explicitly excluding `@` using a case.

- Naturally, the more scalable solution is to establish what something **isn’t** — preventing the need to maintain/grow a “blacklist” of invalid characters.

- However, if `@` is a special case — perhaps its wiser to blacklist it.
