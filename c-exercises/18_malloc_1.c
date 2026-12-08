#include <stdio.h>
#include <stdlib.h>

int main()
{
    int num;
    scanf("%d ",&num);
    char *str=(char *)(malloc)(num);
    char *p1=str;
    char *p2=str+num-2;

    fgets(str,num,stdin);
    str[num-1]='\0';

    while(p1<p2)
    {
        char *temp;
        *temp = *p1;
        *p1=*p2;
        *p2=*temp;
        p1++;
        p2--;
    }
    printf("%s",str);
    free(str);
    return 0;
}