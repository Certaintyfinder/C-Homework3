#include <iostream>

using namespace std;

struct HelloPrinter {
    HelloPrinter() {
        cout << "Hello, ";
    }
};

struct WorldPrinter {
    WorldPrinter() {
        cout << "world!" << endl;
    }
};

HelloPrinter h; 
WorldPrinter w; 

int main() {
    return 0;
}