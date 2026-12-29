#include <stdio.h>

int factorial(int n)
{
    int result = 1;
    for (int i = 1; i <= n; i++)
    {
        result *= i;
    }
    return result;
}

int main()
{
    int n;
    scanf("%d", &n);

    int temp = n;
    int sum = 0;

    printf("%d,", n);

    while (temp > 0)
    {
        int digit = temp % 10;
        int f = factorial(digit);

        sum += f;
        printf("%d", f);

        temp /= 10;

        if (temp > 0)
            printf("+");
    }

    printf("=%d\n", sum);

    if (sum == n)
        printf("Yes\n");
    else
        printf("No\n");

    return 0;
}