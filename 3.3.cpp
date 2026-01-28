#include <iostream>
#include <vector>
#include <algorithm> 
#include <iterator> 
#include <cmath> 

using namespace std;

class Nth_Power {
private:
    int exponent;
public:
    // Constructor: sets the power 
    Nth_Power(int n) : exponent(n) {}
    int operator()(int x) const {
        return static_cast<int>(std::pow(x, exponent));
    }
};

// Main function
int main() {
    vector<int> v = {1, 2, 3, 4, 5};

    Nth_Power cube{3};

    cout << cube(7) << endl; // Should print 343

    transform(v.begin(), v.end(),
              ostream_iterator<int>(cout, ", "), 
              cube);
    
    return 0;
}