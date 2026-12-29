#include <stdio.h>

int main()
{
    double e;
    scanf("%lf", &e);

    int n = 2;

    while (4.0 / (2 * n - 1) >= e)
    {
        n++;
    }

    printf("%d", n);

    return 0;
}