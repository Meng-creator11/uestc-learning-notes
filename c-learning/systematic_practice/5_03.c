#include <stdio.h>

// 整数降序
void sort_int(int a[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (a[j] > a[i])
            {
                int t = a[i];
                a[i] = a[j];
                a[j] = t;
            }
        }
    }
}

// 浮点数升序
void sort_float(double a[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (a[j] < a[i])
            {
                double t = a[i];
                a[i] = a[j];
                a[j] = t;
            }
        }
    }
}

int main(void)
{
    double temp;
    int ints[10], cnt_i = 0;
    double floats[10];
    int cnt_f = 0;

    for (int i = 0; i < 10; i++)
    {
        scanf("%lf", &temp);
        if (temp == (int)temp)
        {
            ints[cnt_i++] = (int)temp;
        }
        else
        {
            floats[cnt_f++] = temp;
        }
    }

    sort_int(ints, cnt_i);
    sort_float(floats, cnt_f);

    for (int i = 0; i < cnt_i; i++)
    {
        printf("%d ", ints[i]);
    }
    printf("\n");
    for (int i = 0; i < cnt_f; i++)
    {
        printf("%.2f ", floats[i]);
    }
    printf("\n");
    return 0;
}
