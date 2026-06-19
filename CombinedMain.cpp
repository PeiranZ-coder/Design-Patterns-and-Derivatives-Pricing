#include <iostream>

// Forward declarations for functions from other files
int partI_main();
int partII_main();

// Function declarations for main program sections
void Part1();
void Part2();
void Part3();
void Part4();


int main() {
    std::cout << "=== Running All Programs ===" << std::endl;
    // Execute main program components
    std::cout << "\n=== Running main.cpp functions ===" << std::endl;
    Part1();
    Part2();
    Part3();
    Part4();
    // Execute Part I implementation
    std::cout << "\n=== Running PartIMain.cpp ===" << std::endl;
    partI_main();
    // Execute Part II implementation
    std::cout << "\n=== Running PartIIMain.cpp ===" << std::endl;
    partII_main();
    std::cout << "\n=== All programs completed successfully ===" << std::endl;

    return 0;
}