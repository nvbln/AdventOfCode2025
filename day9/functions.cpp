#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <unordered_set>

#include "functions.h"

Coords getCoordsFromString(std::string str) {
    std::vector<int> tokens;
    size_t posStart = 0;
    size_t posEnd = 0;
    
    posEnd = str.find(",", posStart);
    if (posEnd == std::string::npos) {
        std::cout << "Error: could not find y coordinate";
    }

    return Coords{std::stoi(str.substr(0, posEnd)), 
            std::stoi(str.substr(posEnd + 1, std::string::npos))};
}

long getSurfaceAreaOfTwoCoords(Coords coords1, Coords coords2) {
    return (long) (std::abs(coords2.x - coords1.x) + 1) * (std::abs(coords2.y - coords1.y) + 1);
}

std::vector<Edge> convertCoordsToEdges(std::vector<Coords> coords) {
    std::vector<Edge> edges;
    for (int i = 0; i < coords.size(); i++) {
        Coords coords1 = coords[i];
        Coords coords2;
        if (i + 1 >= coords.size()) {
            coords2 = coords[0]; 
        } else {
            coords2 = coords[i+1];
        }

        edges.push_back(Edge{coords1, coords2});
    }

    return edges;
}

bool isCoordInEdge(Edge edge, Coords coord) {
    // Not using the existing "contains" function, because we now include
    // the borders.
    if (edge.coord1.x == edge.coord2.x && edge.coord1.x == coord.x) {
        return edge.coord1.y >= coord.y && edge.coord2.y <= coord.y
                || edge.coord1.y <= coord.y && edge.coord2.y >= coord.y;
    }

    if (edge.coord1.y == edge.coord2.y && edge.coord1.y == coord.y) {
        return edge.coord1.x >= coord.x && edge.coord2.x <= coord.x
                || edge.coord1.x <= coord.x && edge.coord2.x >= coord.x;
    }
    
    return false;
}

bool isCoordInAnyEdge(std::vector<Edge> edges, Coords coord) {
    for (Edge edge : edges) {
        if (isCoordInEdge(edge, coord)) {
            return true;
        }
    }

    return false;
}

int determinePolygonOrientation(std::vector<Coords> coords) {
    /* Determines the direction of the polygon (clockwise
       (versus counter-clockwise) using the shoelace formula.
    */
    int sum = 0;
    Coords nextCoord;
    for (int i = 0; i < coords.size(); i++) {
        if (i + 1 < coords.size()) {
            nextCoord = coords[i+1];
        } else {
            nextCoord = coords[0];
        }

        sum += (coords[i].x * nextCoord.y) - (nextCoord.x * coords[i].y);
    }

    return 0.5 * sum;
}

char getEdgeOrientation(Edge edge) {
    if (edge.coord1.x == edge.coord2.x) {
        if (edge.coord1.y < edge.coord2.y) {
            return 'u';
        } else {
            return 'd';
        }
    } else {
        if (edge.coord1.x < edge.coord2.x) {
            return 'r';
        } else {
            return 'l';
        }
    }

    return '.';
}

std::vector<Coords> getAllBorderCoords(std::vector<Edge> edges) {
    std::vector<Coords> borderCoords;
    for (int i = 0; i < edges.size(); i++) {
        Edge edge = edges[i];
        Edge prevEdge = i > 1 ? edges[i-1] : edges[edges.size() - 1];
        Edge nextEdge = i + 1 < edges.size() ? edges[i+1] : edges[0];

        char orientation = getEdgeOrientation(edge);
        if (orientation == 'u') {
            for (int i = edge.coord1.y; i <= edge.coord2.y; i++) {
                if (!isCoordInAnyEdge(edges, {edge.coord1.x+1, i})) {
                    borderCoords.push_back({edge.coord1.x+1, i});
                }
            }
        } else if (orientation == 'd') {
            for (int i = edge.coord2.y; i <= edge.coord1.y; i++) {
                if (!isCoordInAnyEdge(edges, {edge.coord1.x-1, i})) {
                    borderCoords.push_back({edge.coord1.x-1, i});
                }
            }
        } else if (orientation == 'l') {
            for (int i = edge.coord2.x; i <= edge.coord1.x; i++) {
                if (!isCoordInAnyEdge(edges, {i, edge.coord1.y+1})) {
                    borderCoords.push_back({i, edge.coord1.y+1});
                }
            }
        } else if (orientation == 'r') {
            for (int i = edge.coord1.x; i <= edge.coord2.x; i++) {
                if (!isCoordInAnyEdge(edges, {i, edge.coord1.y-1})) {
                    borderCoords.push_back({i, edge.coord1.y-1});
                }
            }
        }
    }

    return borderCoords;
}

std::vector<Coords> getRectangleCoords(Coords coord1, Coords coord2) {
    /* Corners are double, but algorithm-wise this shouldn't matter
       and performance-wise this should be negligible. */

    // Get all edges
    Edge edge1{coord1, Coords{coord1.x, coord2.y}};
    Edge edge2{coord1, Coords{coord2.x, coord1.y}};
    Edge edge3{coord2, Coords{coord2.x, coord1.y}};
    Edge edge4{coord2, Coords{coord1.x, coord2.y}};

    std::vector<Coords> rectCoords;

    for (Edge edge : std::vector<Edge>{edge1, edge2, edge3, edge4}) {
        char orientation = getEdgeOrientation(edge);
        if (orientation == 'u') {
            for (int i = edge.coord1.y; i <= edge.coord2.y; i++) {
                rectCoords.push_back(Coords{edge.coord1.x, i});
            }
        } else if (orientation == 'd') {
            for (int i = edge.coord2.y; i <= edge.coord1.y; i++) {
                rectCoords.push_back(Coords{edge.coord1.x, i});
            }
        } else if (orientation == 'r') {
            for (int i = edge.coord1.x; i <= edge.coord2.x; i++) {
                rectCoords.push_back(Coords{i, edge.coord1.y});
            }
        } else if (orientation == 'l') {
            for (int i = edge.coord2.x; i <= edge.coord1.x; i++) {
                rectCoords.push_back(Coords{i, edge.coord1.y});
            }
        }
    }

    return rectCoords;
}

bool commonElementsInVectors(const std::vector<Coords> &rectCoords, const std::unordered_set<Coords> &borderCoordsLookup) {
    for (Coords x : rectCoords) {
        if (borderCoordsLookup.count(x)) {
            return true;
        }
    }

    return false;
}
