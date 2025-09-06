# Game Theory - Grundy Numbers & MEX Implementation

This repository contains C++ implementations of fundamental concepts in combinatorial game theory, specifically focusing on **Grundy Numbers** and **MEX (Minimum Excludant)** calculations.

## 📁 Files Overview

### 1. `grundy-numbers-basic.cpp`
Complete implementation of Grundy numbers for various game scenarios including:
- Standard Nim game
- Subtraction games
- Custom game rules
- Multiple game position combinations

### 2. `mex-basic.cpp`
Comprehensive MEX (Minimum Excludant) implementations with:
- Basic MEX calculations
- Optimized algorithms
- Dynamic operations
- Game theory applications

## 🎮 What are Grundy Numbers?

**Grundy numbers** (also called Nimbers) are a way to analyze impartial games where:
- Both players have the same moves available
- Perfect information is available
- The game always terminates
- The last player to move wins

### Key Properties:
- **Grundy number 0** = Losing position
- **Grundy number ≠ 0** = Winning position
- Multiple games are combined using **XOR operation**

## 🔢 What is MEX?

**MEX (Minimum Excludant)** is the smallest non-negative integer that doesn't appear in a given set.

**Examples:**
- MEX({1, 2, 3}) = 0
- MEX({0, 2, 4}) = 1
- MEX({0, 1, 2, 4, 5}) = 3

## 🚀 How to Compile and Run

### Prerequisites
- C++ compiler (g++, clang++, or MSVC)
- C++11 or later standard

### Compilation Commands

```bash
# Compile Grundy Numbers implementation
g++ -o grundy grundy-numbers-basic.cpp -std=c++11

# Compile MEX implementation
g++ -o mex mex-basic.cpp -std=c++11
```

### Running the Programs

```bash
# Run Grundy Numbers examples
./grundy

# Run MEX examples
./mex
```

## 📊 Program Features

### Grundy Numbers Basic (`grundy-numbers-basic.cpp`)

#### Functions Implemented:
- `calculateMEX(vector<int>& values)` - Calculate MEX of a set
- `grundyNim(int n)` - Grundy number for standard Nim
- `calculateGrundySubtraction(int n)` - Subtraction game Grundy numbers
- `calculateGrundyCustom(int n)` - Custom game rules
- `combineGrundyNumbers(vector<int>& grundyValues)` - Combine multiple games
- `isWinningPosition(int grundyNumber)` - Check if position is winning

#### Game Examples:
1. **Standard Nim**: Grundy number equals pile size
2. **Subtraction Game**: Can subtract 1, 2, or 3
3. **Custom Game**: Remove 1 stone or leave only 1
4. **Multiple Games**: Combine using XOR operation

### MEX Basic (`mex-basic.cpp`)

#### Functions Implemented:
- `calculateMEX(const vector<int>& values)` - Basic MEX calculation
- `calculateMEXOptimized(const vector<int>& values)` - Optimized version
- `calculateMEXRange(int l, int r, const vector<int>& exclude)` - Range MEX
- `DynamicMEX` class - Interactive MEX operations
- `GameMEX` class - Game theory applications

#### Features:
1. **Basic MEX**: Standard implementation using sets
2. **Optimized MEX**: Boolean array for better performance
3. **Dynamic MEX**: Add/remove elements interactively
4. **Range MEX**: MEX within specified ranges
5. **Game Applications**: Nim and subtraction games

## 📈 Example Outputs

### Grundy Numbers Example:
```
=== Grundy Numbers Basic Implementation ===

1. Standard Nim Grundy Numbers:
Pile size 0: Grundy = 0
Pile size 1: Grundy = 1
Pile size 2: Grundy = 2
...

2. Subtraction Game (can subtract 1, 2, or 3):
n = 0: Grundy = 0
n = 1: Grundy = 1
n = 2: Grundy = 2
n = 3: Grundy = 3
n = 4: Grundy = 0
...
```

### MEX Example:
```
=== MEX (Minimum Excludant) Basic Implementation ===

=== Basic MEX Tests ===
Test 1: {} -> MEX = 0
Test 2: {1} -> MEX = 0
Test 3: {0} -> MEX = 1
Test 4: {1, 2, 3} -> MEX = 0
Test 5: {0, 2, 3} -> MEX = 1
...
```

## 🎯 Game Theory Applications

### 1. Nim Game
- **Rule**: Remove any number of stones from a single pile
- **Grundy Number**: Equals the pile size
- **Winning Strategy**: XOR of all pile sizes should be non-zero

### 2. Subtraction Games
- **Rule**: Can subtract specific numbers (e.g., 1, 2, or 3)
- **Grundy Calculation**: MEX of reachable positions
- **Pattern**: Often shows periodic behavior

### 3. Multiple Game Positions
- **Combination**: Use XOR of individual Grundy numbers
- **Winning**: Combined Grundy number ≠ 0
- **Strategy**: Make moves to force Grundy number to 0

## 🔍 Algorithm Complexity

| Function | Time Complexity | Space Complexity |
|----------|----------------|------------------|
| Basic MEX | O(n log n) | O(n) |
| Optimized MEX | O(n + max_value) | O(max_value) |
| Grundy Calculation | O(n × m) | O(n) |
| Game Combination | O(k) | O(1) |

Where:
- n = number of elements
- m = number of possible moves
- k = number of games to combine

## 🧠 Key Concepts Explained

### Sprague-Grundy Theorem
> The Grundy number of a game position is the MEX of the Grundy numbers of all positions reachable in one move.

### Winning Strategy
1. Calculate Grundy number of current position
2. If Grundy number = 0: **Losing position**
3. If Grundy number ≠ 0: **Winning position**
4. Make a move that forces opponent into Grundy number = 0

### Multiple Games
- Combine games using **XOR** operation
- Each game contributes its Grundy number
- Overall position: XOR of all individual Grundy numbers

## 📚 Further Reading

- **Combinatorial Game Theory** by Berlekamp, Conway, and Guy
- **Winning Ways for Your Mathematical Plays** - Volume 1
- **Sprague-Grundy Theorem** mathematical proofs
- **Impartial Games** theory and applications

## 🤝 Contributing

Feel free to:
- Add new game implementations
- Optimize existing algorithms
- Add more test cases
- Improve documentation

## 📄 License

This project is for educational purposes. Feel free to use and modify as needed.

---

**Happy Gaming and Learning! 🎮📊**
