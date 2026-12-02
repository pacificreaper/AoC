#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>

int calculateDistance(const std::string& program, const std::string& waypoints) {
    int index = 0;
    int position = 0;
    int distance = 0;

    while (position < program.size()) {
        index = ++index % waypoints.size();
        ++distance;
        if (program[position] == waypoints[index]) {
            ++position;
        }
    }

    return distance;
}

int main() {
    std::ifstream input("input.txt");
    if (!input) {
        std::cerr << "Could not open input.txt\n";
        return 1;
    }
    
    std::string program;
    std::getline(input, program);
    
    const std::string waypoints = "roygbv";

    // Part 1
    std::cout << "Distance: " << calculateDistance(program, waypoints) << '\n';
    
    // Part 2
    std::string sortedProgram = program;
    std::sort(sortedProgram.begin(), sortedProgram.end(),
              [&waypoints](char a, char b) {
                  return waypoints.find(a) < waypoints.find(b);
              });
    
    std::string rearrangedProgram = "";
    
    const char firstWaypoint = sortedProgram[0];
    while (firstWaypoint == sortedProgram[0]) {
        rearrangedProgram += sortedProgram[0];
        sortedProgram.erase(0, 1);
    }
    std::reverse(sortedProgram.begin(), sortedProgram.end());
    rearrangedProgram += sortedProgram;
    
    std::cout << "Distance: " << calculateDistance(rearrangedProgram, waypoints) << '\n';
}
