#include <fstream>
#include <iostream>
#include <string>
#include <map>

int main() {
    std::ifstream input("input.txt");
    if (!input) {
        std::cerr << "Could not open input.txt\n";
        return 1;
    }

    std::string line;
    
    // Part 1
    std::map<int, int> idCounts = {};
    
    while (std::getline(input, line)) {
        idCounts[std::stoi(line)]++;
    }
    
    std::vector<std::pair<int, int>> sortedCounts(idCounts.begin(), idCounts.end());
    std::sort(sortedCounts.begin(), sortedCounts.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    
    auto mostCommonIds = sortedCounts;
    mostCommonIds.resize(3);
    
    int multiplicationResult = 1;
    
    for (const auto& pair : mostCommonIds) {
        multiplicationResult *= pair.first;
    }
    
    std::cout << "Most common ID multiplication: " << multiplicationResult << '\n';
    
    // Part 2
    std::reverse(sortedCounts.begin(), sortedCounts.end());
    auto leastCommonIds = sortedCounts;
    leastCommonIds.resize(3);
    
    multiplicationResult = 1;
    
    for (const auto& pair : leastCommonIds) {
        multiplicationResult *= pair.first;
    }
    
    std::cout << "Least common ID multiplication: " << multiplicationResult << '\n';
}
