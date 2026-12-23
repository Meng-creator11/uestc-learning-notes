#include <stdio.h>
#include <string.h>
#include <stdlib.h>
char *str_bin(char *str1,char *str2)
{
    char *p1=str1;
    char *p2=str2;
    static char *p=NULL;
    p=(char *)malloc((strlen(str1)+strlen(str2)+1)*sizeof(char));
    char *q=p;
    while(*p1!='\0'&&*p2!='\0')
    {
        if(*p1==*p2)
        {
            *(q++)=*(p1++);
            *(q++)=*(p2++);
        }
        else if(*p1>*p2)
        {
            *(q++)=*(p2++);
        }
        else
        {
            *(q++)=*(p1++);
        }
    }
    while(*p1!='\0')
    {
        *(q++)=*(p1++);
    }
    while(*p2!='\0')
    {
        *(q++)=*(p2++);
    }
    return p;
}
int main()
{
    char c1[100];
    char c2[100];
    char *p1=c1;
    char *p2=c2;
    scanf("%s",p1);
    scanf("%s",p2);

    char *p=str_bin(p1,p2);
    
    printf("%s",p);

    free(p);
    return 0;
}