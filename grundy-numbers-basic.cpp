#include <bits/stdc++.h>
using namespace std;

// Function to calculate MEX (Minimum Excludant) of a set
int calculateMEX(vector<int>& values) {
    set<int> uniqueValues(values.begin(), values.end());
    int mex = 0;
    while (uniqueValues.count(mex)) {
        mex++;
    }
    return mex;
}

// Grundy number calculation for Nim game with single pile
int grundyNim(int n) {
    // In standard Nim, Grundy number equals the pile size
    return n;
}

// Grundy number calculation for subtraction game
// Players can subtract 1, 2, or 3 from the pile
vector<int> grundySubtraction;

int calculateGrundySubtraction(int n) {
    if (n < 0) return 0;
    if (grundySubtraction[n] != -1) return grundySubtraction[n];
    
    vector<int> reachable;
    
    // Possible moves: subtract 1, 2, or 3
    if (n >= 1) reachable.push_back(calculateGrundySubtraction(n - 1));
    if (n >= 2) reachable.push_back(calculateGrundySubtraction(n - 2));
    if (n >= 3) reachable.push_back(calculateGrundySubtraction(n - 3));
    
    grundySubtraction[n] = calculateMEX(reachable);
    return grundySubtraction[n];
}

// Grundy number for game where you can remove 1 or remove all but 1
vector<int> grundyCustom;

int calculateGrundyCustom(int n) {
    if (n <= 1) return 0;
    if (grundyCustom[n] != -1) return grundyCustom[n];
    
    vector<int> reachable;
    
    // Move 1: Remove 1 stone
    reachable.push_back(calculateGrundyCustom(n - 1));
    
    // Move 2: Remove all but 1 stone
    reachable.push_back(calculateGrundyCustom(1));
    
    grundyCustom[n] = calculateMEX(reachable);
    return grundyCustom[n];
}

// Function to combine multiple game positions using XOR
int combineGrundyNumbers(vector<int>& grundyValues) {
    int result = 0;
    for (int value : grundyValues) {
        result ^= value;
    }
    return result;
}

// Check if current position is winning or losing
bool isWinningPosition(int grundyNumber) {
    return grundyNumber != 0;
}

int main() {
    cout << "=== Grundy Numbers Basic Implementation ===" << endl;
    
    // Example 1: Standard Nim
    cout << "\n1. Standard Nim Grundy Numbers:" << endl;
    for (int i = 0; i <= 10; i++) {
        cout << "Pile size " << i << ": Grundy = " << grundyNim(i) << endl;
    }
    
    // Example 2: Subtraction Game (subtract 1, 2, or 3)
    cout << "\n2. Subtraction Game (can subtract 1, 2, or 3):" << endl;
    int maxN = 15;
    grundySubtraction.resize(maxN + 1, -1);
    grundySubtraction[0] = 0; // Base case
    
    for (int i = 0; i <= maxN; i++) {
        cout << "n = " << i << ": Grundy = " << calculateGrundySubtraction(i) << endl;
    }
    
    // Example 3: Custom Game
    cout << "\n3. Custom Game (remove 1 or leave 1):" << endl;
    grundyCustom.resize(maxN + 1, -1);
    grundyCustom[0] = grundyCustom[1] = 0; // Base cases
    
    for (int i = 0; i <= maxN; i++) {
        cout << "n = " << i << ": Grundy = " << calculateGrundyCustom(i) << endl;
    }
    
    // Example 4: Multiple Game Positions
    cout << "\n4. Combining Multiple Games:" << endl;
    vector<int> gamePositions = {3, 5, 7}; // Three piles in Nim
    vector<int> grundyValues;
    
    for (int pos : gamePositions) {
        grundyValues.push_back(grundyNim(pos));
    }
    
    int combinedGrundy = combineGrundyNumbers(grundyValues);
    cout << "Piles: ";
    for (int i = 0; i < gamePositions.size(); i++) {
        cout << gamePositions[i];
        if (i < gamePositions.size() - 1) cout << ", ";
    }
    cout << endl;
    cout << "Individual Grundy numbers: ";
    for (int i = 0; i < grundyValues.size(); i++) {
        cout << grundyValues[i];
        if (i < grundyValues.size() - 1) cout << ", ";
    }
    cout << endl;
    cout << "Combined Grundy number: " << combinedGrundy << endl;
    cout << "Position is " << (isWinningPosition(combinedGrundy) ? "WINNING" : "LOSING") << endl;
    
    // Example 5: MEX calculation demonstration
    cout << "\n5. MEX Calculation Examples:" << endl;
    vector<vector<int>> mexExamples = {
        {1, 2, 3},
        {0, 2, 4},
        {1, 3, 5, 7},
        {0, 1, 2, 3, 5}
    };
    
    for (auto& example : mexExamples) {
        cout << "Set: {";
        for (int i = 0; i < example.size(); i++) {
            cout << example[i];
            if (i < example.size() - 1) cout << ", ";
        }
        cout << "} -> MEX = " << calculateMEX(example) << endl;
    }
    
    return 0;
}
