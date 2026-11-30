#include "quicksort.h"


static void swap(int *t, size_t i, size_t j)
{
    int tmp = t[i];
    t[i] = t[j];
    t[j] = tmp;
}

static size_t partition(int *t, size_t n)
{
    int pivot = t[n - 1];
    size_t i = 0;
    
    for(size_t j = 0; j < n - 1; j++)
    {
        if(t[j] < pivot)
        {
            swap(t, i, j);
            i++;
        }
    }

    swap(t, i, n - 1);

    return i;
}

void quicksort(int *t, size_t n)
{
    if(1 < n) // debut = 0 & fin = n -1 -> debut < fin -> 0 < n - 1 -> 1 < n 
    {
        size_t p = partition(t, n);
        quicksort(t, p);
        quicksort(t + p + 1, n - p -1);
    }
}


