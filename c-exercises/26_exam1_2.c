#include <stdio.h>
#define CAPACITY 128
typedef struct 
{
    int len;
    int data[CAPACITY];
}list;
int *is_increasing(list *L)
{
    int *p=L->data;
    int *temp;
    for(int i=0;i<L->len;i++,p++)
    {
        if(*p>*(p+1))
        {
            return p;
        }
    }
    return NULL;
}
int main()
{
    list l,*L=&l;

    scanf("%d",&L->len);
    int *p=L->data;

    for(int i=0;i<L->len;++i,++p)
        scanf("%d",p);

    p=is_increasing(L);

    if(p==NULL)
    {
        printf("yes\n");
    }
    else
    {
        printf("%d %d\n",*p,*(p+1));
    }
    for(int i=0;i<10000000000;i++)
    {

    }
    return 0;
}