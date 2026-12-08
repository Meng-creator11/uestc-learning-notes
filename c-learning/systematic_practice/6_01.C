#include <stdio.h>

int main(void)
{
    int m, n;
    scanf("%i %i", &m, &n);
    int a[m], b[n], c[m+n];
    
    for (int i = 0; i < m; i++)
    {
        scanf("%i", &a[i]);
    }
    
    for (int i = 0; i < n; i++)
    {
        scanf("%i", &b[i]);
    }

   //a and b are sorted arrays. We will merge them into array c in sorted order.
    int i = 0,j = 0,k = 0;
    while (i < m && j < n)
    {
        if (a[i] < b[j])
        {
            c[k++] = a[i++];
        }
        else
            c[k++] = b[j++];
    }
    if (i < m)
    {
        for (; i < m; i++)
        {
            c[k++] = a[i];
        }
    }
    if (j < n)
    {
        for (; j < n; j++)
        {
            c[k++] = b[j];
        }
    }

    for (int i = 0; i < m+n; i++)
    {
        printf("%i ", c[i]);
    }
    return 0;
}