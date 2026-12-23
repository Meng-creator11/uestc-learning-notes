#include <stdio.h>
#include <stdlib.h>
void bubble_sort(int *a,int num)
{
    for(int i=0;i<num-1;i++)
    {
        int *p = a;
        for(int j=0;j<num-i-1;j++,p++)
        {
            if(*(p)>*(p+1))
            {
            int temp;
            temp=*p;
            *p=*(p+1);
            *(p+1)=temp;
            }
        }
    }
}
int main()
{
    int m,n;
    scanf("%d %d",&m,&n);
    int *a1=(int *)malloc(m*sizeof(int));
    int *a2=(int *)malloc(n*sizeof(int));
    int *merge=(int *)malloc((m+n)*sizeof(int));
    int *p=a1;
    int *q=a2;
    int *s=merge;

    for(int i=0;i<m;i++,p++)
    {
        scanf("%d",p);
    }
    for(int i=0;i<n;i++,q++)
    {
        scanf("%d",q);
    }
    p=a1;
    q=a2;

    bubble_sort(a1, m);
    bubble_sort(a2, n);

    while(p-a1<m&&q-a2<n)
    {
        if(*p==*q)
        {
            *(s++)=*(p++);
            q++;
        }
        else if(*p>*q)
        {
            *(s++)=*(q++);
        }
        else
        {
            *(s++)=*(p++);
        }
    }
    while(p-a1<m)
    {
        *(s++)=*(p++);
    }
    while(q-a2<n)
    {
        *(s++)=*(q++);
    }

    int num=s-merge;
    

    for(s=merge;s-merge<num;s++)
    {
        printf("%d ",*s);
    }

    free(a1);
    free(a2);
    free(merge);
    return 0;
}