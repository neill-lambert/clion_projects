#include <stdio.h>

// Define a structure to represent an object
typedef struct {
    // Data members
    int value;

    // Function pointer for a method
    void (*print)( struct MyObject *);
} MyObject;

// Method to print the value of the object
void printValue(const MyObject *obj) {
    printf("Object value: %d\n", obj->value);
}

// Function to initialize an object
void initializeObject(MyObject *obj, int initialValue) {
    obj->value = initialValue;
    obj->print = (void*)(&printValue); // Assign the function pointer
}

int main() {
    // Create an instance of MyObject
    MyObject myObj;

    // Initialize the object
    initializeObject(&myObj, 42);

    // Use the object's method
    myObj.print((void *)(&myObj));

    return 0;
}
