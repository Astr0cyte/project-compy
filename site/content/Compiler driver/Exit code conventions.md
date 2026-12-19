
There are two different contexts, each with its own convention.

|Where|Success|Failure|Notes|
|---|---|---|---|
|**`main`** (the program's exit status)|`0`|`1`|Or `EXIT_SUCCESS`/`EXIT_FAILURE` from `<stdlib.h>`. Avoid `-1` here, because exit statuses run 0–255 and `-1` turns into 255.|
|**Helpers returning `int`**|`0`|`-1`|Common C/POSIX style, used by many system functions.|
|**Helpers returning a pointer**|the pointer|`NULL`|E.g. your `genFileName`, or `malloc`.|

As long as you're consistent, any reasonable scheme works. This one is the most widely recognised.


