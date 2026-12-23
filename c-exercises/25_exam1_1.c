#include <stdio.h>
int summary(int n)
{
    int temp;
    int sum=0;
    for(int i=0;i<n;i++)
    {
        scanf("%d",&temp);
        if(temp%3==0)
        {
            sum+=temp;
        }
    }
    return sum;
}
int main()
{
    int N;
    scanf("%d",&N);
    printf("%d",summary(N));
    for(int i=0;i<10000000000;i++)
    {
        
    }
    return 0;
}