#include <stdio.h>
void reverse(int a[],int len)
{
    int *p1=a;
    int *p2=a+len-1;
    while(p1-p2<0)
    {
        int temp;
        temp=*p1;
        *p1=*p2;
        *p2=temp;
        p1++;
        p2--;
    }
}
int main()
{
    int a[12]={1,2,3,4,5,6,7,8,9,10,11,12};
    reverse(a,12);
    for(int i=0;i<12;i++)
    {
        printf("%d ",a[i]);
    }
    for(int i=0;i<100000000000000000;i++)
    {


    }
    return 0;
}