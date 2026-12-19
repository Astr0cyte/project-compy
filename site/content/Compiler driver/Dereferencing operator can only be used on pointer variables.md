#breakthrough 

- Thats the only place that it makes sense.
- Why?

# First: there is one layer of dereferencing being performed *implictly* behind the scenes for all variables.


- When you read a variable, for example, there is a layer of implicit “go to the address of this variable and access the value stored there” that happens.

# Second: `*` is a *second, explicit* layer of dereferencing being performed.

- But this only works for pointer variables. `*` fundamentally means “go to this address and do something with what is stored there”, naturally this means `*` can only be used on variables that store an address: pointer variables.

# Third: this extends further — `**` does the same thing but *twice*

- `argv` does this because its an **(1)** array of addresses. **(2)** Those addresses point to arrays of characters (i.e., “strings” — but C doesnt have strings).
	- Those are the two layers, so `argv` is declared as `**argv` in parameters of a function that uses it (often main).



