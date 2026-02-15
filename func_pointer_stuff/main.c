#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>

//void sighandler(int);
//int (*myFunctionPtr)(int,int);
// // this is a function called functionFactory which receives parameter n
// // and returns a pointer to another function which receives two ints
// // and it returns another int
// int (*functionFactory(int n))(int, int) {
//     printf("Got parameter %d", n);
//     int (*functionPtr)(int,int) = &addInt;
//     return functionPtr;
// }
//
// typedef int (*myFuncDef)(int, int);
// // note that the typedef name is indeed myFuncDef
//
// myFuncDef functionFactory2(int n) {
//     printf("Got parameter %d", n);
//     myFuncDef functionPtr = &addInt;
//     return functionPtr;
// }
// void sighandler(int signum) {
//     printf("Caught signal %d, coming out...\n", signum);
//     exit(1);
// }

int addInt(int n, int m) {
    return n+m;
}
// // this is a function called functionFactoryWoArgs which receives no parameters
// // and returns a pointer to another function which receives two ints
// // and it returns another int
int (*functionFactoryWoArgs(void))(int, int) {
    int (*functionPtr)(int,int) = &addInt;
    return functionPtr;
}
int add2to3(int (*functionPtr)(int, int)) {
    return (*functionPtr)(2, 3);
}


int main() {
   // signal(SIGINT, sighandler);
     printf("sum = %d", add2to3(functionFactoryWoArgs()));


    //myFuncDef functionPtr2 = functionFactory2(10);
    //printf("functionPtr2 is %d\n", add2to3(*functionPtr2));
    // myFunctionPtr = &addInt;
    // int sum = (*myFunctionPtr)(2, 3); // sum == 5
    // const myFuncDef functionPtrNow;
    //
    // //int sum2 = add2to3(functionPtr2); // sum2 == 5
    // printf("sum is %d \n", sum);
    //printf("sum2 is %d \n", sum2);
    //printf("functionPtr2 is %d\n", add2to3(*functionPtr2));
    return 0;
}

