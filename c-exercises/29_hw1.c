#include <stdio.h>
//递推法数列求和
float summ(float x,int n)
{
    float a = 1;
    float sum = 1;
    for (int i = 1; i < n; i++)
    {
        a *= -x / (i + 1);
        sum += a;
    }
    return sum;
}
int main()
{
    float x;
    int n;
    scanf("%f",&x);
    scanf("%d", &n);
    float sum;
    if(n==1)
    {
        sum=1;
    }
    if(n>1)
    {
       sum=summ(x,n);
    }
    printf("%f",sum);
    return 0;
}