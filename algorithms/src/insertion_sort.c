#include "insertion_sort.h"

void insertion_sort(int *t, size_t n)
{   
    for(size_t i = 1; i < n; i++)
    {
        int tmp  = t[i];
        int j = (int)(i - 1);
        while(j >=0 && t[j] > tmp)
        {
            t[j + 1] = t[j];
            j--;
        }
        t[j + 1] = tmp;
    }

}

