# assembly
Assembly and Machine Language et al

## C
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
```

## IA64

```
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
## ARM64
```
gcc -o arm64-add add.c

objdump -d arm64-add | grep -A 9 '<_main>:'
0000000100000460 <_main>:
100000460: d100c3ff    	sub	sp, sp, #0x30
100000464: a9027bfd    	stp	x29, x30, [sp, #0x20]
100000468: 910083fd    	add	x29, sp, #0x20
10000046c: b81fc3bf    	stur	wzr, [x29, #-0x4]
100000470: 52800208    	mov	w8, #0x10               ; =16
100000474: b81f83a8    	stur	w8, [x29, #-0x8]
100000478: 52800408    	mov	w8, #0x20               ; =32
10000047c: b81f43a8    	stur	w8, [x29, #-0xc]
100000480: b85f43a9    	ldur	w9, [x29, #-0xc]
```

