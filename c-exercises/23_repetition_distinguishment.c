#include <stdio.h>
#include <string.h>
int main()
{
    char str1[100],str2[100];
    char *s1=str1;
    char *s2=str2;
    scanf("%99s",str1);
    scanf("%99s",str2);
    int sum=0,times=0;
    int pos[100]={0};
    int len1=strlen(str1),len2=strlen(str2);
    if(len1<len2)
    {
        printf("NO");
    }
    while(*s1!='\0')
    {
        if(*s1==*s2)
        {
            sum++;
            s2++;
            s1++;
        }
        else
        {
            sum--;
            s2 = str2;
            s1--;
        }
        if(sum==len2)
        {
            times++;
            pos[times-1]=s1-str1-len2;
            sum=0;
            s2=str2;
            s1=s1-len2+2;
        }
    }
    if(times==0)
    {
        printf("NO");
    }
    for (int i=0;i<times;i++)
    {
        printf("%d %d ",i+1,pos[i]);
    }

    printf("total times:%i",times);


    for(int i = 0;i<10000000000;i++)
    {

    }
    return 0;
}