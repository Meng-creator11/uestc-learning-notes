#include <stdio.h>
int main()
{
	int i = 5, j, k;
    j = i++;
    k = ++i;
    printf("%d %d %d\n", i, j, k);

    i = 5;
    printf("%d\n", i++ + i++);
    printf("%d\n", i);

    i = 5;
    printf("%d\n", ++i + ++i);
    return 0;
}
