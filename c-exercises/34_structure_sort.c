#include <stdio.h>
#include <string.h>

struct book
{
    char name[50];
    float price;
    int classification;
};
void bubble_sort(struct book *p,int n)
{
    struct book *t=p;
    for(int i=0;i<n;i++)
    {
        p=t;
        for(int j=0;j<n-i-1;j++,p++)
        {
            if(p->price>(p+1)->price||(p->price==(p+1)->price&&strcmp(p->name,(p+1)->name)>0))
            {
                struct book temp;
                temp=*p;
                *p=*(p+1);
                *(p+1)=temp;
            }
        }
    }
}
int main()
{
    struct book books[100];
    struct book *p=books;
    int n;
    scanf("%d",&n);
    for(int i=0;i<n;i++)
    {
        scanf("%s %f %d",books[i].name,&books[i].price,&books[i].classification);
    }
    bubble_sort(p,n);
    p=books;
    for(int i=0;i<n;i++,p++)
    {
        printf("%s,%.2f,%d\n",p->name,p->price,p->classification);
    }
    return 0;
}