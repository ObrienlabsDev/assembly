#include <stdio.h>
int main(void) {
	register int a = 16;
	register int b = 32;
	a += b;
	printf("%d\n", a);
	return a;
}
