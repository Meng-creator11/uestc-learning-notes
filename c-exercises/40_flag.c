#include <stdio.h>
int main()
{
    int n;
    scanf("%d",&n);
    int a[9][9];
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)
        {
            scanf("%d",&a[i][j]);
        }
    }
    int area=0;
    for (int i = 1; i < n-1; i++)
    {
        for (int j = 1; j < n-1; j++)
        {
            if(a[i][j]==1)
            continue;
            if(a[i][j]==0)
            {
                int left = 0, right = 0;
                int up = 0, down = 0;
                for(int k=0;k<j;k++)
                {
                    if(a[i][k]==1)
                    {
                        left=1;
                        break;
                    }
                }
                for (int k = j+1; k < n; k++)
                {
                    if (a[i][k] == 1)
                    {
                        right = 1;
                        break;
                    }
                }
                for (int k = 0; k < i; k++)
                {
                    if (a[k][j] == 1)
                    {
                        up = 1;
                        break;
                    }
                }
                for (int k = i+1; k < n; k++)
                {
                    if (a[k][j] == 1)
                    {
                        down = 1;
                        break;
                    }
                }

                if(left&&right&&up&&down)
                {
                    area++;
                }
            }
        }
    }
    printf("%d\n",area);
    return 0;
}