#include <iostream>
#include <vector>
#include <unordered_map>

#include "functions.h"

std::shared_ptr<Node> extractNodeFromLine(std::string line) {
    auto node = std::make_shared<Node>();
    size_t pos = line.find(":");
    node->name = line.substr(0, pos);

    // Cut string until after the next space. 
    line = line.substr(pos+2, std::string::npos);
    while (pos != std::string::npos) {
        pos = line.find(" ");
        node->connectionNames.push_back(line.substr(0, pos));
        line = line.substr(pos+1);
    }

    return node;
}

std::shared_ptr<Node> getNodeWithName(std::vector<std::shared_ptr<Node>> nodes, std::string name) {
    for (auto node : nodes) {
        if (node->name == name) {
            return node;
        }
    } 

    return nullptr;
}

std::vector<std::shared_ptr<Node>> connectAllNodes(std::vector<std::shared_ptr<Node>> nodes) {
    for (auto node : nodes) {
        for (std::string connName : node->connectionNames) {
            auto connNode = getNodeWithName(nodes, connName);
            if (connNode != nullptr) {
                node->connections.push_back(connNode);
            }
        }
    }

    return nodes;
}

int getResultFromMemo(std::vector<std::tuple<int, std::shared_ptr<Node>>> memo, std::string name) {
    for (auto result : memo) {
        if (std::get<1>(result)->name == name) {
            return std::get<0>(result);
        }
    }

    return -1;
}

int findPathToOutDevice(std::shared_ptr<Node> startNode, std::unordered_map<std::string, int> &memo) {
    auto it = memo.find(startNode->name);
    if (it != memo.end()) {
        return it->second;
    }

    int paths = 0;
    for (std::string nodeName : startNode->connectionNames) {
        if (nodeName == "out") {
            paths++;
        }
    }

    for (auto node : startNode->connections) {
        paths += findPathToOutDevice(node, memo);
    }

    memo[startNode->name] = paths;
    return paths;
}

bool pathContainsDacFft(std::vector<std::shared_ptr<Node>> path) {
    bool containsDac = false;
    bool containsFft = false;
    for (auto node : path) {
        if (node->name == "dac") {
            containsDac = true;
        } else if (node->name == "fft") {
            containsFft = true;
        }
    }

    return containsDac && containsFft;
}

long findSelectivePathToOutDevice(std::shared_ptr<Node> startNode, std::vector<std::shared_ptr<Node>> path, int maxDepth, std::string goalNode, std::unordered_map<std::string, long> &memo) {
    auto it = memo.find(startNode->name);
    if (it != memo.end()) {
        return it->second;
    }

    path.push_back(startNode);

    long paths = 0;
    for (std::string nodeName : startNode->connectionNames) {
        if (nodeName == goalNode) { //&& pathContainsDacFft(path)) {
            paths++;
        }
    }

    for (auto node : startNode->connections) {
        paths += findSelectivePathToOutDevice(node, path, maxDepth, goalNode, memo);
    }

    memo[startNode->name] = paths;
    return paths;
}
