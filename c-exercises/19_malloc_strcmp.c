#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    int num1,num2;
    scanf("%d %d",&num1,&num2);
    getchar();
    char *str1=(char *)(malloc)(num1);
    char *str2=(char *)(malloc)(num2);

    char *p1=str1;
    char *p2=str2;

    fgets(str1,num1,stdin);
    getchar();
    fgets(str2,num2,stdin);

    int equal=0;
    while((*p1!='\0')&&(*p2!='\0'))
    {
        if (*p1!=*p2)
        {
            equal=1;
        }
        p1++;
        p2++;
    }

    if (equal==0)
    {
        printf("equal!");
    }
    else
    {
        printf("not equal!");
    }
    return 0;
}