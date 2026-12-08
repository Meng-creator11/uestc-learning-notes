#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
	int num;
	scanf("%d ",&num);
	char *str=(char *)malloc(num);
	char *p=str;
	fgets(str,num,stdin);
	str[num-1]='\0';
	int n=0,c=0,e=0;
	while(*p!='0')
	{
		if((*p>='0')&&(*p<='9'))
		{
			n++;
		}
		else if ((*p>='a')&&(*p<='z'))
		{
			c++;
		}
		else
		{
			e++;
		}
		p++;
	}
	
	printf("%s %d %d %d",str,n,c,e);
	free(str);
	return 0;
}
