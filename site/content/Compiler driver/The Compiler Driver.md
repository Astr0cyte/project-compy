
> Related commits: 
> 	23440dd
> 	1470ac8
> 	92214c0
> 	27e956c
> 	8799dde

- Before you can even get to the compiler, the ***real*** first hurdle of Nora Sandler’s book is the compiler driver.
- This hurdle is the barrier to entry. Creating the driver helped me revise/brush up on essential C concepts.

- In my implementation, the role of the compiler driver is to orchestrate the compiler stages:
	- It controls the flow through the various stages of compilation. 
	- It *calls* each function corresponding to each compilation stage: e.g., `lex()`, `parse`()…

