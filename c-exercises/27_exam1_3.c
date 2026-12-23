#include <stdio.h>
#include <string.h>
int repeat_char(char *s,char c)
{
    int len=strlen(s);
    int cnt=0;
    for(int i=0;i<len;i++,s++)
    {
        if(*s==c)
        cnt++;
    }
    return cnt;
}
char S[100];
int main()
{
    char c;
    c=getchar();
    scanf("%s",S);
    printf("%d\n",repeat_char(S,c));
    for(int i=0;i<10000000000000;i++)
    {
        
    }
    return 0;
}