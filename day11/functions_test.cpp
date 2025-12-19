#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include "functions.h"

TEST_CASE("Check if node is extract from line correctly") {
    std::string line = "aaa: bbb ccc ddd";
    Node node;
    node.name = "aaa";
    node.connectionNames = {"bbb", "ccc", "ddd"};
    CHECK(*extractNodeFromLine(line) == node); 
}

TEST_CASE("Check if correct node is retrieved") {
    auto node1 = std::make_shared<Node>(Node{"aaa", {}, {}});
    auto node2 = std::make_shared<Node>(Node{"bbb", {}, {}});
    auto node3 = std::make_shared<Node>(Node{"ccc", {}, {}});
    CHECK(getNodeWithName({node1, node2, node3}, "bbb")->name == "bbb");
}

TEST_CASE("Check if all nodes become connected") {
    auto node1 = std::make_shared<Node>(Node{"aaa", {"bbb", "ccc"}, {}});
    auto node2 = std::make_shared<Node>(Node{"bbb", {"aaa", "ccc"}, {}});
    auto node3 = std::make_shared<Node>(Node{"ccc", {"aaa", "bbb"}, {}});
    auto nodes = connectAllNodes({node1, node2, node3});
    CHECK(nodes[0]->connections[0]->name == "bbb");
    CHECK(nodes[0]->connections[1]->name == "ccc");
    CHECK(nodes[2]->connections[0]->name == "aaa");
    CHECK(nodes[2]->connections[1]->name == "bbb");
}

TEST_CASE("Check if it correctly checks dac and fft in path") {
    auto svrNode = std::make_shared<Node>(Node{"svr", {}, {}});
    auto dacNode = std::make_shared<Node>(Node{"dac", {}, {}});
    auto fftNode = std::make_shared<Node>(Node{"fft", {}, {}});
    auto outNode = std::make_shared<Node>(Node{"out", {}, {}});
    std::vector<std::shared_ptr<Node>> path1 
        = std::vector<std::shared_ptr<Node>>{svrNode, dacNode, fftNode, outNode};
    CHECK(pathContainsDacFft(path1));

    std::vector<std::shared_ptr<Node>> path2 
        = std::vector<std::shared_ptr<Node>>{svrNode, fftNode, dacNode, outNode};
    CHECK(pathContainsDacFft(path2));

    std::vector<std::shared_ptr<Node>> path3
        = std::vector<std::shared_ptr<Node>>{svrNode, dacNode, outNode};
    CHECK(!pathContainsDacFft(path3));

    std::vector<std::shared_ptr<Node>> path4
        = std::vector<std::shared_ptr<Node>>{svrNode, fftNode, outNode};
    CHECK(!pathContainsDacFft(path4));

    std::vector<std::shared_ptr<Node>> path5
        = std::vector<std::shared_ptr<Node>>{svrNode, outNode};
    CHECK(!pathContainsDacFft(path5));

    std::vector<std::shared_ptr<Node>> path6 
        = std::vector<std::shared_ptr<Node>>{svrNode, fftNode, dacNode};
    CHECK(pathContainsDacFft(path6));
}
