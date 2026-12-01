#include "binary_search.h"

ptrdiff_t binary_search(const int *t, size_t n, int target)
{
    size_t left = 0;
    size_t right = n;

    while (left < right)
    {
        size_t middle = left + (right - left) / 2;

        if(t[middle] == target) return (ptrdiff_t)middle;
        else if(t[middle] < target)
        {
            left = middle + 1;
        } 
        else {
            right = middle;
        }
    }
    
    return -1;
}