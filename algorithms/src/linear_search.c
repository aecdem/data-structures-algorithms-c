#include "linear_search.h"


ptrdiff_t linear_search(const int *t, size_t size, int target)
{
    for(size_t i = 0; i < size; i++)
    {
        if(t[i] == target) return (ptrdiff_t)i;
    }
    return -1;
}