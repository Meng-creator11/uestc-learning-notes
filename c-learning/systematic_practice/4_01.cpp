#include <stdio.h>
int main()
{	int n,k,a[32],b=0;
	scanf("%d %d",&n,&k);
	while(n!=0)
	{	a[b]=n%2;
		n/=2;
		b++;
	}
	for(int i=b;i>=0;i--)
	{printf("%d",a[i]);
	}
	if(a[0]==1){
	printf("jishu");}
	else if (a[0]==0) {
	printf("oushu");}
	return 0;
}
