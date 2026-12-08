#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char s[100];
    char *p1=s;
    fgets(s,100,stdin);
    char t[100];
    char *p2=t;
    char q[100];
    char *p3=q;
    while(!isalpha(*p1))
    {
        *p2=*p1;
        p2++;
        p1++;
    }
    p1++;
    while(*p1!='\0')
    {
        *p3=*p1;
        p1++;
        p3++;
    }
    double n;
    n=(atoi(p2))*pow(10,atoi(p3));
}