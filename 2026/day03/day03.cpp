#include <iostream>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::fstream input("input.txt");
    if (!input) {
        std::cerr << "Could not open input.txt\n";
        return 1;
    }
    
    std::string line;
    
    // Part 1
    std::vector<std::string> map;
    while (std::getline(input, line)){
        map.push_back(line);
    }
    
    /* e.g. map:
     * "#...#...#.....#.....#"
     * "###.###.#.###.#####.#"
     * "#...###.#.#.#.##..#.#"
     * "#...#...#...#.......#"
     */
    
    int squareCount = 0;
    
    int row = 0;
    while (row + 1 < map.size()) {
        std::vector<std::pair<int, int>> positionDistancePairs = {};
        std::vector<int> treePositions;
        
        for (int i = 0; i < map[row].size(); i++) {
            if (map[row][i] == '#') {
                treePositions.push_back(i);
            }
        }
        
        if (treePositions.size() >= 2) {
            for (int i = 0; i < treePositions.size(); ++i) {
                for (int j = i + 1; j < treePositions.size(); ++j) {
                    int left = treePositions[i];
                    int distance = treePositions[j] - left;
                    positionDistancePairs.emplace_back(left, distance);
                }
            }
            
            for (const auto& pair : positionDistancePairs) {
                int position = pair.first;
                int distance = pair.second;
                
                if (row + distance < map.size()) {
                    if (map[row + distance][position] == '#') {
                        if (position + distance < map[row + distance].size() && map[row + distance][position + distance] == '#') {
                            squareCount++;
                        }
                    }
                    
                }
            }
        }
        ++row;
    }
    
    std::cout << "Number of squares: " << squareCount << std::endl;
    
    // Part 2
    std::vector<std::pair<int, int>> trees;
    for (int row = 0; row < map.size(); ++row) {
        for (int col = 0; col < map[row].size(); ++col) {
            if (map[row][col] == '#') {
                trees.emplace_back(row, col);
            }
        }
    }

    int squares = 0;
    for (int i = 0; i < trees.size(); ++i) {
        for (int j = i + 1; j < trees.size(); ++j) {
            const auto& a = trees[i];
            const auto& b = trees[j];
            int rowDistance = b.second - a.second;
            int columnDistance = a.first - b.first;

            int rowA = a.first + rowDistance;
            int colA = a.second + columnDistance;
            int rowB = b.first + rowDistance;
            int colB = b.second + columnDistance;
            
            if (rowA >= 0 && rowB < map.size() &&
                colA >= 0 && colA < map[rowA].size() &&
                colB >= 0 && colB < map[rowB].size() &&
                map[rowA][colA] == '#' && map[rowB][colB] == '#') {
                ++squares;
            }

            rowA = a.first - rowDistance;
            colA = a.second - columnDistance;
            rowB = b.first - rowDistance;
            colB = b.second - columnDistance;
            
            if (rowA >= 0 && rowB < map.size() &&
                colA >= 0 && colA < map[rowA].size() &&
                colB >= 0 && colB < map[rowB].size() &&
                map[rowA][colA] == '#' && map[rowB][colB] == '#') {
                ++squares;
            }
        }
    }

    std::cout << "Number of squares: " << squares / 4 << '\n';
}
