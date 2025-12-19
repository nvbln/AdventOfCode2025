#include <iostream>
#include <vector>
#include <chrono>
#include <unordered_map>

#include "functions.h"

int main() {
    std::string inputLine;

    std::vector<std::shared_ptr<Node>> nodes;

    while(getline(std::cin, inputLine)) {
        if (inputLine.length() <= 0) {
            continue;
        }

        nodes.push_back(extractNodeFromLine(inputLine));
    }

    // Now we can actually connect all the nodes with one another.
    nodes = connectAllNodes(nodes);

    // Part 1
    if (false) {
        // Performance measure
        auto start = std::chrono::high_resolution_clock::now();
        for (volatile int i = 0; i < 10000; i++) {
            std::unordered_map<std::string, int> memo;
            auto startNode = getNodeWithName(nodes, "you");
            int paths = findPathToOutDevice(startNode, memo);
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
        std::cout << "Time: " << duration.count() / 10000 << "ns\n";

        //std::cout << "Number of paths: " << paths << '\n'; 
    }

    // Part 2
    if (true) {
        std::vector<std::vector<std::string>> pairs = {
                {"svr", "dac"}, {"dac", "fft"}, {"fft", "out"},
                {"svr", "fft"}, {"fft", "dac"}, {"dac", "out"}
        };

        std::vector<long> results(pairs.size(), 0);
        for (int i = 0; i < pairs.size(); i++) {
            auto pair = pairs[i];
            auto startNode = getNodeWithName(nodes, pair[0]);
            std::unordered_map<std::string, long> memo;
            long paths = findSelectivePathToOutDevice(startNode, {}, nodes.size(), pair[1], memo);
            std::cout << "Paths: " << paths << '\n';
            results[i] = paths;
        }
        long totalPaths = (results[0] * results[1] * results[2]) + (results[3] * results[4] * results[5]);

        std::cout << "Number of paths: " << totalPaths << '\n'; 
    }

    return 0;
}

