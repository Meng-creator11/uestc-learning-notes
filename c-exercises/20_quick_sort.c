#include <stdio.h>
#include <string.h>

void swap(int *a,int *b);
int partition(int arr[],int low,int high);
void quickSort(int arr[],int low,int high)
{
    if(low < high)
    {
        int pi = partition(arr,low,high);
        quickSort(arr,low,pi-1);
        quickSort(arr,pi+1,high);
    }
}

void swap(int *a,int *b)
{
        int temp;
        temp = *a;
        *a = *b;
        *b = temp;
}
int partition(int arr[], int low, int high)
{
    int pi = high;
    int i = low - 1;
    int j = low;
    for (j = low; j < pi; j++)
    {
        if (arr[j] <= arr[pi])
        {
            i++;
            swap(&arr[j],&arr[i]);
        }
    }
    swap(&arr[pi],&arr[i+1]);
    return i+1;
}