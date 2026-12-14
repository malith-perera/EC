#include "ec_queue.h"
#include <stdio.h>


void
fixed_enqueue(int *arr, int size, int *start, int *count, int value)
{
    if (*count < size) {
        if(*start + *count >= size) {
            arr[*start + *count - size] = value;
        }
        else {
            arr[*start + *count] = value;
        }
        (*count)++;
    }
    else {
        printf("Queue is full. Cannot fixed_enqueue\n");
    }
}


int
fixed_dequeue(int *arr, int size, int *start, int *count)
{
    if(*count > 0)
    {
        (*count)--; 

        if(*start + 1 >= size)
        {
            int s = *start;
            *start = 0;
            return arr[s];
        }
        else
        {
            return arr[(*start)++];
        }
    }
    else
    {
        printf("Queue is empty. Cannot fixed_dequeue\n");

        return -1;
    }
}
