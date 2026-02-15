#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

#define B(x) S_to_binary_(#x)

static inline unsigned long long S_to_binary_(const char *s)
{
    unsigned long long i = 0;
    while (*s) {
        i <<= 1;
        i += *s++ - '0';
    }
    return i;
}

char* stringToBinary(char* s)
{
    if(s == NULL) return 0; /* no input string */
    char *binary = malloc(sizeof(s)*8);
    strcpy(binary,"");
    char *ptr = s;
    int i;

    for(; *ptr != 0; ++ptr)
    {

        /* perform bitwise AND for every bit of the character */
        for(i = 7; i >= 0; --i){
            (*ptr & 1 << i) ? strcat(binary,"1") : strcat(binary,"0");
        }


    }

    return binary;
}

int main()
{
    char input[32];
    printf("input please.");
    scanf("%31s", input);
    printf("you entered %s\n", input);
    printf("which is %llu in decimal\n", S_to_binary_(input));

    return 0;
}
