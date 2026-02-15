#include<stdio.h>

// Symbolic size
#define SIZE_OF_ARRAY (4)

// pointer to array of (SIZE_OF_ARRAY) integer pointers
typedef int *(*p_array_t)[SIZE_OF_ARRAY];

// Declaration : compiler should throw error
// if not matched with definition
int *(*function(int *arg))[4];

// Definition  : 'function' returning pointer to an
// array of integer pointers
p_array_t function(int *arg)
{
    // initialize the array
    static int values[SIZE_OF_ARRAY] = {1, 2, 3, 4};
    // array of integer pointers
    static int *arr[SIZE_OF_ARRAY] = {NULL};
    // Initialize the array with pointers to values
    for(int i = 0; i < SIZE_OF_ARRAY; i++) {
        arr[i] = &values[i];
    }

    // return this
    p_array_t pRet = &arr;

    return pRet;
}

int main()
{
    int j = 1;
    int* p_j = &j;
    p_array_t p_arr = function(p_j);
//  printf("%p\n", *p_arr);
    printf("%d\n", *(*p_arr)[3]);
    for (int i = 0; i < SIZE_OF_ARRAY; i++) {
        printf("%d\n", *(*p_arr)[i]);
    }
    return 0;
}