#include <stdio.h>

// Singleton class definition
typedef struct {
    // Add your member variables here
    int data;
} Singleton;

// Static instance of the Singleton class
static Singleton instance;

// Function to get the instance of the Singleton class
Singleton* getSingletonInstance() {
    return &instance;
}

// Function to initialize the Singleton instance
void initializeSingleton() {
    // Perform any initialization here
    instance.data = 0;
}

// Example usage
int main() {
    // Initialize the Singleton instance
    initializeSingleton();
    initializeSingleton();

    // Get the Singleton instance
    Singleton* singleton = getSingletonInstance();
    Singleton* singleton2 = getSingletonInstance();

    // Access and modify data
    printf("Initial data: %d\n", singleton->data);

    // Modify data
    singleton->data = 42;

    // Access modified data
    printf("Modified data: %d\n", singleton->data);

    return 0;
}
