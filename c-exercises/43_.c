#include <stdio.h>
// 冒泡排序及提前终止优化
void bubble_sort(int *a,int n)
{
    for(int i=0;i<n-1;i++)
    {
        int *p = a;
        int times=0;
        for(int j=0;j<n-i-1;j++,p++)
        {
            if(*p>*(p+1))
            {
                times++;
                int temp=*p;
                *p=*(p+1);
                *(p+1)=temp;
            }
        }
        if(times==0)
        {
            break;
        }
    }
}

//顺序查找
int find(int *a,int n,int b)
{
    int *p=a;
    for(int i=0;i<n;i++,p++)
    {
        if(*p==b)
        {
            return p-a;
        }
    }
    return -1;
}
//二分查找
int erfenfind(int *a, int n, int b)
{
    int left = 0;
    int right = n - 1;
    while (left <= right)
    {
        int mid = left + (right - left) / 2;
        if (a[mid] == b)
            return mid;
        else if (a[mid] < b)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}
//数组原地逆置
void reverse(int *a,int n)
{
    int *p=a,*q=a+n;
    int temp;
    while(p-q<0)
    {
        temp=*p;
        *p=*q;
        *q=temp;
        p++;
        q--;
    }
}
//数组元素插入，假设有序
void put(int *a,int n,int b)
{
    int *c=malloc((n+1)*sizeof(int));
    int *p1 = a,*p2 = c;
    int flag=0;
    for (int i = 0; i < n; i++, p1++)
    {
        if (*p1 >= b&&flag==0)
        {
            *(p2++)=b;
            *(p2++)=*p1;
            flag=1;
        }
        *(p2++)=*p1;
    }
    if(flag==0)
    {
        *p2=b;
    }
}
void put(int *a, int *n, int b)
{
    int i = *n - 1;

    while (i >= 0 && a[i] > b)
    {
        a[i + 1] = a[i];
        i--;
    }

    a[i + 1] = b;
    (*n)++;
}
//数组元素删除
int delete(int *a,int *n,int b)
{
    int loc=-1;
    for(int i=0;i<*n;i++)
    {
        if(a[i]==b)
        {
            loc=i;
            break;
        }
    }
    if(loc==-1)
    {
        return -1;
    }
    for(int i=loc;i<*n-1;i++)
    {
        a[i]=a[i+1];
    }
    (*n)--;
    return 1;
}
//有序数组去重
void deletesame(int *a,int *n)
{
    int *b=malloc(*n*sizeof(int));
    b[0]=a[0];
    int j=0;
    for(int i=1;i<*n;i++)
    {
        if(b[j]!=a[i])
        {
            b[++j]=a[i];
        }
    }
    *n=j+1;
    for(int i=0;i<*n;i++)
    {
        a[i]=b[i];
    }
    free(b);
}
void deletesame(int *a, int *n)
{
    if (*n <= 1)
        return;

    int j = 0;

    for (int i = 1; i < *n; i++)
    {
        if (a[j] != a[i])
        {
            a[++j] = a[i];
        }
    }

    *n = j + 1;
}
int gcd(int a,int b)
{
    int t;
    while(b!=0)
    {
        t = a % b;
        a = b;
        b = t;
    }
    return a;
}
int lcm(int a,int b)
{
    int t;
    int c=a,d=b;
    while (b != 0)
    {
        t = a % b;
        a = b;
        b = t;
    }
    int lcm=c/a*d;
    return lcm;
}
int isprime(int a)
{
    if(a<2)
    return -1;
    for(int i=0;i<=a/i;i++)
    {
        if(a%i==0)
        {
            return 0;
        }
    }
    return 1;
}
int divide(int a)
{
    if(a==1)
    return 1;
    int b[100];
    int cnt[100];
    int j=0;
    while(a!=0)
    {
        for (int i = 0; i <= a / i; i++)
        {
            if (a % i == 0)
            {
                b[j]=i;
            }
        }
    }
}