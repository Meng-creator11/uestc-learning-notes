#include <stdio.h>
int lcm(int a, int b)
{
    int t;
    int c = a, d = b;
    while (b != 0)
    {
        t = a % b;
        a = b;
        b = t;
    }
    int lcm = c / a * d;
    return lcm;
}
int main()
{
    printf("%d", lcm(3, 15));
    return 0;
}