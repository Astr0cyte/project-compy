#breakthrough 

- `Char`: a 1-byte/8-bit variable.
- `Char*`: an 8-byte/64-bit variable.

## How is `char*` 8-byte?

- Char* means “char pointer”. It is a pointer variable.
- By nature of being a pointer, it holds an address which are 8-bytes/64-bits in length.

## But why `char*` ? Why not `long*`?

- Both end up being the exact same size, which is confusing.
- ==The purpose of the type declaration on a pointer variable is to tell the compiler what to do after dereferencing the address stored in the pointer==!

## How variable declarations affect behaviour once a pointer is dereferenced:

> “Behaviour” = what we do with the value once dereferenced.

|What you want to read|Size in bytes|C pointer type|Assembly instruction|
|---|---|---|---|
|1 character (`'A'`)|1|`char *`|`movzbl (%rax), %eax`|
|1 integer (`42`)|4|`int *`|`movl (%rax), %eax`|
|1 long **or** 1 address|8|`long *` or `char **`|`movq (%rax), %rax`|
|8 characters (`"ABCDEFGH"`)|8|`char *` (in a loop)|`movzbl (%rax), %edx`, `movzbl 1(%rax), %edx` … `movzbl 7(%rax), %edx` (8 loads, 1 byte each)|
|8 addresses (`argv[0..7]`)|64|`char **` (in a loop)|`movq (%rax), %rdx`, `movq 8(%rax), %rdx` … `movq 56(%rax), %rdx` (8 loads, 8 bytes each)|
