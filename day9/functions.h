#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include <vector>
#include <cstddef>

struct Coords {
    int x;
    int y;

    bool operator==(const Coords& other) const {
        return x == other.x && y == other.y;
    }
};

struct Edge {
    Coords coord1;
    Coords coord2;
};

namespace std {
    template<>
    struct hash<Coords> {
        std::size_t operator()(const Coords& c) const noexcept {
            std::size_t h1 = std::hash<int>()(c.x);
            std::size_t h2 = std::hash<int>()(c.y);
            return h1 ^ (h2 << 1);
        }    
    };
}

Coords getCoordsFromString(std::string str);

long getSurfaceAreaOfTwoCoords(Coords coords1, Coords coords2);

std::vector<Edge> convertCoordsToEdges(std::vector<Coords> coords);

bool isCoordInEdge(Edge edge, Coords coord);

bool isCoordInAnyEdge(std::vector<Edge> edges, Coords coord);

int determinePolygonOrientation(std::vector<Coords> coords);

char getEdgeOrientation(Edge edge);

std::vector<Coords> getAllBorderCoords(std::vector<Edge> edges);

std::vector<Coords> getRectangleCoords(Coords coord1, Coords coord2);

bool commonElementsInVectors(const std::vector<Coords> &rectCoords, const std::unordered_set<Coords> &borderCoordsLookup);

#endif
