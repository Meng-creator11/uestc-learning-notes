#include <stdio.h>
double ncimi(double x,int n)
 {
    double temp=x;
    for(int i=0;i<2*n-2;i++)
    {
        x*=temp;
    }
    return x;
 }
double xishu(int m)
 {
    double result=1;
    for(int i=1;i<=2*m-1;i++)
    {
        result*=i;
    }
    if(m%2==0)
    {
        result*=-1;
    }
    return result;
 }
int main()
{
    double x;
    int n;
    scanf("%lf %d",&x,&n);
    double answer=0;
    for(int i=1;i<=n;i++)
    {
        answer+=ncimi(x,i)/(double)xishu(i);
    }
    printf("%.8f",answer);
    return 0;
}