#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include <vector>
#include <memory>

struct Node {
    std::string name;
    std::vector<std::string> connectionNames;
    std::vector<std::shared_ptr<Node>> connections;

    bool operator==(const Node &other) const {
        return name == other.name 
            && connectionNames == other.connectionNames 
            && connections == other.connections;
    }
};

std::shared_ptr<Node> extractNodeFromLine(std::string line);

std::shared_ptr<Node> getNodeWithName(std::vector<std::shared_ptr<Node>> nodes, std::string name);

std::vector<std::shared_ptr<Node>> connectAllNodes(std::vector<std::shared_ptr<Node>> nodes);

int findPathToOutDevice(std::shared_ptr<Node> startNode, std::unordered_map<std::string, int> &memo);

bool pathContainsDacFft(std::vector<std::shared_ptr<Node>> path);

long findSelectivePathToOutDevice(std::shared_ptr<Node> startNode, std::vector<std::shared_ptr<Node>> path, int maxDepth, std::string goalNode, std::unordered_map<std::string, long> &memo);

#endif
