#include <iostream>
#include <string>
#include <memory> 
#include <limits>

using namespace std;

// Node structure
struct Node {
    string data; // stores the question text or the animal name
    unique_ptr<Node> yesBranch;
    unique_ptr<Node> noBranch;

    // Constructor
    Node(string val) : data(val), yesBranch(nullptr), noBranch(nullptr) {}

    // Helper to check if this node is a leaf (an Animal)
    bool isLeaf() const {
        return yesBranch == nullptr && noBranch == nullptr;
    }
};

// Global root to hold the game state
unique_ptr<Node> root;

// helper function to read a whole line of text
string readLine() {
    string input;
    getline(cin, input);
    return input;
}

// Helper function to get a yes/no answer
bool getYesNo(const string& prompt) {
    while (true) {
        cout << prompt << " (y/n): ";
        string input = readLine();
        if (input == "y" || input == "Y" || input == "yes") return true;
        if (input == "n" || input == "N" || input == "no") return false;
        cout << "Please enter 'y' or 'n'." << endl;
    }
}

// Initialize the game with 1 question and 2 animals
void initializeGame() {
    cout << "Initializing game state..." << endl;
    root = make_unique<Node>("Does it live in water?");
    
    // 'Yes' branch -> Goldfish
    root->yesBranch = make_unique<Node>("Goldfish");
    
    // 'No' branch -> Cat
    root->noBranch = make_unique<Node>("Cat");
}

void playRound() {
    if (!root) return;

    Node* current = root.get(); // use raw pointer for traversal

    while (!current->isLeaf()) {
        if (getYesNo(current->data)) {
            current = current->yesBranch.get();
        } else {
            current = current->noBranch.get();
        }
    }

    // 2. Make a guess
    cout << "My guess is: " << current->data << endl;
    if (getYesNo("Is that correct?")) {
        cout << "I win! I'm so smart." << endl;
    } else {
        // 3. User wins - Time to learn!
        cout << "I give up! You win." << endl;
        
        cout << "What was the animal you were thinking of? ";
        string newAnimal = readLine();

        cout << "Please type a yes/no question that would distinguish a " 
             << newAnimal << " from a " << current->data << "." << endl;
        cout << "Question: ";
        string newQuestion = readLine();

        bool answerForNew = getYesNo("For a " + newAnimal + ", is the answer yes or no?");

        string oldAnimal = current->data;
        current->data = newQuestion;

        if (answerForNew) {
            // New Animal is YES, Old Animal is NO
            current->yesBranch = make_unique<Node>(newAnimal);
            current->noBranch = make_unique<Node>(oldAnimal);
        } else {
            // New Animal is NO, Old Animal is YES
            current->yesBranch = make_unique<Node>(oldAnimal);
            current->noBranch = make_unique<Node>(newAnimal);
        }
        
        cout << "Thanks! I have updated my knowledge." << endl;
    }
}

int main() {
    cout << "Welcome to the Animal Game!" << endl;
    
    initializeGame();

    while (true) {
        cout << "\n--- Main Menu ---" << endl;
        cout << "1. Play a round" << endl;
        cout << "2. Forget (Reset game)" << endl; // Extra Credit
        cout << "3. Quit" << endl;
        cout << "Enter choice: ";
        
        string choice = readLine();

        if (choice == "1") {
            playRound();
        } else if (choice == "2") {
            // Extra Credit
            initializeGame(); 
            cout << "Game memory wiped and reset to default." << endl;
        } else if (choice == "3") {
            break;
        } else {
            cout << "Invalid choice." << endl;
        }
    }

    return 0;
}