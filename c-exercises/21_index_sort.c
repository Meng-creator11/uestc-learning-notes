#include <stdio.h>
#include <string.h>

#define MAX_NUM 1000
#define MAX_LENGTH 1000

void swapInt(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(char str[][MAX_LENGTH], int index[], int low, int high)
{
    int pivotIndex = index[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (strcmp(str[index[j]], str[pivotIndex]) <= 0)
        {
            i++;
            swapInt(&index[i], &index[j]);
        }
    }

    swapInt(&index[i + 1], &index[high]);
    return i + 1;
}

void quickSort(char str[][MAX_LENGTH], int index[], int low, int high)
{
    if (low < high)
    {
        int pivot = partition(str, index, low, high);

        quickSort(str, index, low, pivot - 1);
        quickSort(str, index, pivot + 1, high);
    }
}

int main(void)
{
    char str[MAX_NUM][MAX_LENGTH];
    int index[MAX_NUM];
    int n = 0;

    while (n < MAX_NUM &&
           fgets(str[n], MAX_LENGTH, stdin) != NULL)
    {
        size_t len = strlen(str[n]);

        if (len > 0 && str[n][len - 1] == '\n')
        {
            str[n][len - 1] = '\0';
        }

        /* 空行结束输入 */
        if (str[n][0] == '\0')
        {
            break;
        }

        index[n] = n;
        n++;
    }

    if (n > 0)
    {
        quickSort(str, index, 0, n - 1);
    }

    for (int i = 0; i < n; i++)
    {
        printf("%s\n", str[index[i]]);
    }

    return 0;
}