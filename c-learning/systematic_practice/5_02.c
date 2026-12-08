#include <stdio.h>

int main(void)
{
    int a[100];
    int N, x, i;
    scanf("%d", &N);
    for (i = 0; i < N; i++)
    {
        scanf("%d", &a[i]);
    }
    scanf("%d", &x);

    // 找插入位置
    i = 0;
    while (i < N && a[i] < x)
    {
        i++;
    }
    // 后移腾出空位
    for (int k = N; k > i; k--)
    {
        a[k] = a[k - 1];
    }
    a[i] = x;
    N++;

    for (int j = 0; j < N; j++)
    {
        printf("%d ", a[j]);
    }
    printf("\n");
    return 0;
}
