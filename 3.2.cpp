#include <iostream>

using namespace std;

// Define a struct/class just to use its constructor
struct WorldPrinter {
    WorldPrinter() {
        cout << "Hello, world!" << endl;
    }
};

// Create a global instance. 
// The constructor runs before main() starts.
WorldPrinter p; 

int main() {
    return 0;
}