# assembly
Assembly and Machine Language et al

## IA64

```
cat add.c
#include <stdio.h>
int main(void) {
	register int a = 16;
	register int b = 32;
	a += b;
	printf("%d\n", a);
	return a;
}

gcc -o add add.c

objdump -d add | grep -A 10 '<main>:'
0000000000001149 <main>:
    1149:	f3 0f 1e fa          	endbr64 
    114d:	55                   	push   %rbp
    114e:	48 89 e5             	mov    %rsp,%rbp
    1151:	41 54                	push   %r12
    1153:	53                   	push   %rbx
    1154:	bb 10 00 00 00       	mov    $0x10,%ebx
    1159:	41 bc 20 00 00 00    	mov    $0x20,%r12d
    115f:	44 01 e3             	add    %r12d,%ebx
    1162:	89 de                	mov    %ebx,%esi
    1164:	48 8d 05 99 0e 00 00 	lea    0xe99(%rip),%rax        # 2004 <_IO_stdin_used+0x4>

objdump -M intel -d add | grep -A 10 '<main>:'
0000000000001149 <main>:
    1149:	f3 0f 1e fa          	endbr64 
    114d:	55                   	push   rbp
    114e:	48 89 e5             	mov    rbp,rsp
    1151:	41 54                	push   r12
    1153:	53                   	push   rbx
    1154:	bb 10 00 00 00       	mov    ebx,0x10
    1159:	41 bc 20 00 00 00    	mov    r12d,0x20
    115f:	44 01 e3             	add    ebx,r12d
    1162:	89 de                	mov    esi,ebx
    1164:	48 8d 05 99 0e 00 00 	lea    rax,[rip+0xe99]        # 2004 <_IO_stdin_used+0x4>
```

