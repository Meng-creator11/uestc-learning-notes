/*#include <stdio.h>

int DeleteValue(int *a, int *n, int x)
{
    int count=0;
    for(int i=0;i<*n;i++)
    {
        if(a[i]==x)
        {
            count++;
            (*n)--;
            for(int j=i;j<*n;j++)
            {
                a[j]=a[j+1];
            }
            i--;
        }
    }
    return count;
}

int main()
{
    int a[100], n, x;

    scanf("%d", &n);

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    scanf("%d", &x);

    int count = DeleteValue(a, &n, x);

    printf("%d\n", count);
    printf("%d\n", n);

    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);

    return 0;
}*/



#include <stdio.h>

typedef struct
{
    int id;
    char name[30];
    int math;
    int english;
    int sum;
} Student;

int SortAndRank(Student *p, int n, int id)
{
    // 1.计算总成绩
    for (int i = 0; i < n; i++)
    {
        p[i].sum = p[i].math + p[i].english;
    }

    // 2.冒泡排序
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (
                p[j].sum < p[j + 1].sum ||

                (p[j].sum == p[j + 1].sum &&
                 p[j].math < p[j + 1].math) ||

                (p[j].sum == p[j + 1].sum &&
                 p[j].math == p[j + 1].math &&
                 p[j].id > p[j + 1].id))
            {
                Student temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }

    // 3.计算排名并查询
    int rank = 1;

    for (int i = 0; i < n; i++)
    {
        if (i > 0 && p[i - 1].sum > p[i].sum)
            rank = i + 1;

        if (p[i].id == id)
            return rank;
    }

    return -1;
}