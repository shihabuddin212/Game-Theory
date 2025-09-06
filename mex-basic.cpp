#include <bits/stdc++.h>
using namespace std;

// Basic MEX (Minimum Excludant) function
int calculateMEX(const vector<int>& values) {
    set<int> valueSet(values.begin(), values.end());
    int mex = 0;
    while (valueSet.find(mex) != valueSet.end()) {
        mex++;
    }
    return mex;
}

// Optimized MEX calculation using boolean array
int calculateMEXOptimized(const vector<int>& values) {
    if (values.empty()) return 0;
    
    int maxVal = *max_element(values.begin(), values.end());
    vector<bool> present(maxVal + 2, false); // +2 to handle edge cases
    
    for (int val : values) {
        if (val >= 0 && val <= maxVal + 1) {
            present[val] = true;
        }
    }
    
    for (int i = 0; i <= maxVal + 1; i++) {
        if (!present[i]) {
            return i;
        }
    }
    
    return maxVal + 1;
}

// MEX of range [l, r] excluding certain values
int calculateMEXRange(int l, int r, const vector<int>& exclude) {
    set<int> excludeSet(exclude.begin(), exclude.end());
    
    for (int i = l; i <= r; i++) {
        if (excludeSet.find(i) == excludeSet.end()) {
            return i;
        }
    }
    
    return r + 1; // If all values in range are excluded
}

// MEX for multiple sets (useful for game theory applications)
vector<int> calculateMultipleMEX(const vector<vector<int>>& sets) {
    vector<int> results;
    
    for (const auto& set : sets) {
        results.push_back(calculateMEX(set));
    }
    
    return results;
}

// Interactive MEX calculator (add/remove elements dynamically)
class DynamicMEX {
private:
    multiset<int> values;
    
public:
    void addValue(int val) {
        values.insert(val);
    }
    
    void removeValue(int val) {
        auto it = values.find(val);
        if (it != values.end()) {
            values.erase(it);
        }
    }
    
    int getMEX() {
        vector<int> uniqueValues;
        set<int> seen;
        
        for (int val : values) {
            if (seen.find(val) == seen.end()) {
                uniqueValues.push_back(val);
                seen.insert(val);
            }
        }
        
        return calculateMEX(uniqueValues);
    }
    
    void displaySet() {
        cout << "Current set: {";
        bool first = true;
        set<int> unique(values.begin(), values.end());
        for (int val : unique) {
            if (!first) cout << ", ";
            cout << val;
            first = false;
        }
        cout << "}" << endl;
    }
};

// MEX operations for game theory
class GameMEX {
public:
    // Calculate MEX for Nim-like games
    static int nimMEX(const vector<int>& piles) {
        int result = 0;
        for (int pile : piles) {
            result ^= pile; // XOR for Nim
        }
        return result;
    }
    
    // MEX for subtraction games
    static int subtractionGameMEX(int n, const vector<int>& allowedMoves) {
        if (n == 0) return 0;
        
        vector<int> reachableStates;
        for (int move : allowedMoves) {
            if (n >= move) {
                reachableStates.push_back(subtractionGameMEX(n - move, allowedMoves));
            }
        }
        
        return calculateMEX(reachableStates);
    }
};

// Utility functions for testing
void testBasicMEX() {
    cout << "=== Basic MEX Tests ===" << endl;
    
    vector<vector<int>> testCases = {
        {},                    // Empty set
        {1},                   // Single element
        {0},                   // Zero only
        {1, 2, 3},            // Starting from 1
        {0, 2, 3},            // Missing 1
        {0, 1, 2, 4, 5},      // Missing 3
        {2, 4, 6, 8},         // Even numbers
        {1, 3, 5, 7},         // Odd numbers
        {0, 1, 2, 3, 4, 5}    // Consecutive
    };
    
    for (int i = 0; i < testCases.size(); i++) {
        cout << "Test " << i + 1 << ": {";
        for (int j = 0; j < testCases[i].size(); j++) {
            cout << testCases[i][j];
            if (j < testCases[i].size() - 1) cout << ", ";
        }
        cout << "} -> MEX = " << calculateMEX(testCases[i]) << endl;
    }
}

void testOptimizedMEX() {
    cout << "\n=== Optimized vs Basic MEX Comparison ===" << endl;
    
    vector<vector<int>> testCases = {
        {1, 2, 3, 5, 8, 13},
        {0, 2, 4, 6, 8, 10},
        {1, 3, 5, 7, 9, 11, 13},
        {0, 1, 2, 3, 5, 8, 13, 21}
    };
    
    for (const auto& testCase : testCases) {
        int basicMEX = calculateMEX(testCase);
        int optimizedMEX = calculateMEXOptimized(testCase);
        
        cout << "Set: {";
        for (int i = 0; i < testCase.size(); i++) {
            cout << testCase[i];
            if (i < testCase.size() - 1) cout << ", ";
        }
        cout << "}" << endl;
        cout << "Basic MEX: " << basicMEX << ", Optimized MEX: " << optimizedMEX;
        cout << " -> " << (basicMEX == optimizedMEX ? "MATCH" : "MISMATCH") << endl;
    }
}

void testDynamicMEX() {
    cout << "\n=== Dynamic MEX Test ===" << endl;
    
    DynamicMEX dynMex;
    vector<int> operations = {1, 3, 0, 5, 2};
    
    for (int val : operations) {
        dynMex.addValue(val);
        dynMex.displaySet();
        cout << "MEX: " << dynMex.getMEX() << endl << endl;
    }
    
    cout << "Removing value 2:" << endl;
    dynMex.removeValue(2);
    dynMex.displaySet();
    cout << "MEX: " << dynMex.getMEX() << endl;
}

int main() {
    cout << "=== MEX (Minimum Excludant) Basic Implementation ===" << endl;
    
    // Basic MEX tests
    testBasicMEX();
    
    // Optimized MEX comparison
    testOptimizedMEX();
    
    // Dynamic MEX test
    testDynamicMEX();
    
    // Range MEX example
    cout << "\n=== Range MEX Example ===" << endl;
    vector<int> exclude = {0, 2, 4};
    int rangeMEX = calculateMEXRange(0, 10, exclude);
    cout << "MEX of range [0, 10] excluding {0, 2, 4}: " << rangeMEX << endl;
    
    // Multiple sets MEX
    cout << "\n=== Multiple Sets MEX ===" << endl;
    vector<vector<int>> multipleSets = {
        {1, 2, 3},
        {0, 2, 4},
        {1, 3, 5},
        {0, 1, 2, 4, 5}
    };
    
    vector<int> mexResults = calculateMultipleMEX(multipleSets);
    
    for (int i = 0; i < multipleSets.size(); i++) {
        cout << "Set " << i + 1 << ": {";
        for (int j = 0; j < multipleSets[i].size(); j++) {
            cout << multipleSets[i][j];
            if (j < multipleSets[i].size() - 1) cout << ", ";
        }
        cout << "} -> MEX = " << mexResults[i] << endl;
    }
    
    // Game theory applications
    cout << "\n=== Game Theory MEX Applications ===" << endl;
    
    // Nim game
    vector<int> nimPiles = {3, 5, 7};
    cout << "Nim piles {3, 5, 7}: XOR = " << GameMEX::nimMEX(nimPiles) << endl;
    
    // Subtraction game example (can subtract 1, 2, or 3)
    cout << "\nSubtraction Game MEX (subtract 1, 2, or 3):" << endl;
    vector<int> moves = {1, 2, 3};
    for (int i = 0; i <= 10; i++) {
        cout << "Position " << i << ": MEX = " << GameMEX::subtractionGameMEX(i, moves) << endl;
    }
    
    return 0;
}
