#include <stdio.h>
void dtob(int d)
{
    int a[12]={0};
    int i = 0;
    do
    {
        a[i++] = d % 2; /* code */
        d/=2;
    } while (d);
    int *p=a+i-1;
    for(int j=0;j<i;j++,p--)
    {
        printf("%d",*p);
    }    
}
int main()
{
    int d;
    scanf("%d",&d);
    dtob(d);
    for(int i=0;i<10000000000;i++)
    {

    }
    return 0;
}