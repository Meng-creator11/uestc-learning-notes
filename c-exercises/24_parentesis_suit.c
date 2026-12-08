#include <stdio.h>

int main()
{
    char str[100];
    char *s=str;
    int cnt1=0,cnt2=0;
    int status=0;
    scanf("%s",str);
    while(*s!='\0')
    {
        if(*s=='(')
        {
            cnt1++;
        }
        else if (*s == ')')
        {
            cnt2++;
            if(cnt1<cnt2)
            {
                printf("not matches\n");
                status=1;
                break;
            }
        }
        s++;
    }
    if(cnt1!=cnt2&&status==0)
    printf("not matches\n");
    else if(status==0)
    {
        printf("matches\n");
    }
    for(int i=0;i<100000000000;i++)
    {

    }
    return 0;
}