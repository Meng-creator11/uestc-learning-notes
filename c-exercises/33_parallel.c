#include <stdio.h>
#include <string.h>
int main()
{
    char str[30];
    scanf("%s",str);
    int len=strlen(str);
    char *p1 = str;
    char *p2 = str+len-1;
    int flag = 0;
     while(p1<=p2)
    {
        if(*(p1++)!=*(p2--))
        flag=1;
    }
    if(flag==0)
    printf("true");
    else
    printf("false");
    return 0;
}