#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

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
    return (std::abs(coords2.x - coords1.x) + 1) * (std::abs(coords2.y - coords1.y) + 1);
}

std::vector<Coords> findCoordsOnCurrentX(std::vector<Coords> coords, int x) {
    std::vector<Coords> coordsOnCurrentX;
    for (Coords coord : coords) {
        if (coord.x == x) {
            coordsOnCurrentX.push_back(coord);
        }
    }

    // Sort
    std::sort(coordsOnCurrentX.begin(), coordsOnCurrentX.end(), 
            [](const Coords& a, const Coords& b) {
                return a.y < b.y;
            }
    );

    return coordsOnCurrentX;
}

std::vector<Coords> findCoordsOnCurrentY(std::vector<Coords> coords, int y) {
    std::vector<Coords> coordsOnCurrentY;
    for (Coords coord : coords) {
        if (coord.y == y) {
            coordsOnCurrentY.push_back(coord);
        }
    }

    // Sort
    std::sort(coordsOnCurrentY.begin(), coordsOnCurrentY.end(), 
            [](const Coords& a, const Coords& b) {
                return a.x < b.x;
            }
    );

    return coordsOnCurrentY;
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

    // TODO: Maybe I should make an explicit test for the wrapping?

    return edges;
}

bool doesAnyEdgeCrossRectangle(std::vector<Coords> coords, int x, int y) {
    // Get all the edges.
    Edge edge1{coords[x], Coords{coords[x].x, coords[y].y}};
    Edge edge2{coords[x], Coords{coords[y].x, coords[x].y}};
    Edge edge3{coords[y], Coords{coords[y].x, coords[x].y}};
    Edge edge4{coords[y], Coords{coords[x].x, coords[y].y}};
    
    // Check for all edges whether it crosses the rectangle.
    std::vector<Edge> edges = convertCoordsToEdges(coords);
    for (Edge probeEdge : edges) {
        return doesEdgeCrossRectangle(std::vector<Edge> {edge1, edge2, edge3, edge4}, probeEdge);
            
    }

    return false;
}

bool doesEdgeContainX(Edge edge, int x) {
    return ((edge.coord1.x > x && edge.coord2.x < x) || (edge.coord1.x < x && edge.coord2.x > x));
}

bool doesEdgeContainY(Edge edge, int y) {
    return ((edge.coord1.y > y && edge.coord2.y < y) || (edge.coord1.y < y && edge.coord2.y > y));
}

bool areEdgesPerpendicular(Edge edge1, Edge edge2) {
    if (edge1.coord1.x == edge1.coord2.x && edge2.coord1.x == edge2.coord2.x) {
        // In both cases, the change is in y -> parallel.
        return false;
    } else if (edge1.coord1.y == edge1.coord2.y && edge2.coord1.y == edge2.coord2.y) {
        // In both cases, the change is in x -> parallel.
        return false;
    }

    return true;
}

bool doesEdgeCrossRectangle(std::vector<Edge> rectangleEdges, Edge edge) {
    // Checks if the edge crosses any of the rectangle edges.
    for (Edge rectangleEdge : rectangleEdges) {
        // Only perpendicular edges will cross one another.
        if (areEdgesPerpendicular) {
            if (rectangleEdge.coord1.x == rectangleEdge.coord2.x) {
                // Changes in y-dim.
                // So does the rectangle edge contain the y-coordinate of the edge?
                // And does the x-coordinate of the edge cross the rectangle's edge's x?
                if (doesEdgeContainY(rectangleEdge, edge.coord1.y)
                        && doesEdgeContainX(edge, rectangleEdge.coord1.x)) {
                    return true; 
                }
            } else if (rectangleEdge.coord1.y == rectangleEdge.coord2.y) {
                // Changes in the x-dim.
                // So does the rectangle edge contain the x-coordinate of the edge?
                // And does the y-coordinate of the edge cross the rectangle's edge's x?
                if (doesEdgeContainX(rectangleEdge, edge.coord1.x)
                        && doesEdgeContainY(edge, rectangleEdge.coord1.y)) {
                    return true; 
                }
            }
        }
    }

    // Check if any edges are inside the rectangle.
    // Assumption: order is used like in "doesAnyEdgeCrossRectangle". 
    int x1 = rectangleEdges[0].coord1.x;
    int x2 = rectangleEdges[2].coord1.x;
    int y1 = rectangleEdges[0].coord1.y;
    int y2 = rectangleEdges[2].coord1.y;
    // A very similar test to doesEdgeContainX/Y is done. 
    // But we check if it may also be on the border. This
    // is OK if the other coord is also on the border or inside.
    /*if (((edge.coord1.x >= x && edge.coord2.x <= x) && (edge.coord1.x <= x && edge.coord2.x >= x))
        && ((edge.coord1.y >= y && edge.coord2.y <= y) && (edge.coord1.y <= y && edge.coord2.y >= y)) {
        return true;
    }*/

    // Check if Coord1 of edge is inside/on the border
    bool coord1XInside = (edge.coord1.x >= x1 && edge.coord1.x <= x2) || (edge.coord1.x <= x1 && edge.coord1.x >= x2);
    bool coord2XInside = (edge.coord2.x >= x1 && edge.coord2.x <= x2) || (edge.coord2.x <= x1 && edge.coord2.x >= x2);

    bool coord1YInside = (edge.coord1.y >= y1 && edge.coord1.y <= y2) || (edge.coord1.y <= y1 && edge.coord1.y >= y2);
    bool coord2YInside = (edge.coord2.y >= y1 && edge.coord2.y <= y2) || (edge.coord2.y <= y1 && edge.coord2.y >= y2);

    if (coord1XInside && coord2XInside && coord1YInside && coord2YInside) {
        // Edge case: edge is exactly on the border.
        //if (!edgeIsOnTopOfEdge(rectangleEdges, edge, x1, x2, y1, y2)) {
        return true;
        //}
    }

    return false;
} 

bool edgeIsOnTopOfEdge(std::vector<Edge> edges, Edge probeEdge, int x1, int x2, int y1, int y2) {
    return false;
    // TODO: Implement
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

bool isCoordInAnyEdge(std::vector<Coords> coords, Coords coord) {
    std::vector<Edge> edges = convertCoordsToEdges(coords);
    for (Edge edge : edges) {
        if (isCoordInEdge(edge, coord)) {
            return true;
        }
    }

    return false;
}

bool hitsCoordOnWayToZeroX(std::vector<Coords> coords, Coords originCoord) {
    for (Coords coord : coords) {
        if (coord.y == originCoord.y && coord.x <= originCoord.x) {
            return true;
        }
    }
    
    return false;
} 

bool hitsCoordOnWayToZeroY(std::vector<Coords> coords, Coords originCoord) {
    for (Coords coord : coords) {
        if (coord.x == originCoord.x && coord.y <= originCoord.y) {
            return true;
        }
    }
    
    return false;
} 

int getNumEdgesToZeroX(std::vector<Edge> edges, Coords coord) {
    int numEdges = 0;
    for (Edge edge : edges) {
        if (edge.coord1.x <= coord.x && doesEdgeContainY(edge, coord.y)) {
            // If we did the 'hitsCoordsOnWayToZeroX()' check,
            // it should not be possible for a parallel edge
            // to be encountered here, but we check for sanity.
            if (areEdgesPerpendicular(edge, {{0, coord.y}, {coord.x, coord.y}})) {
                numEdges++;
            }
        }
    }

    return numEdges; 
}

int getNumEdgesToZeroY(std::vector<Edge> edges, Coords coord) {
    int numEdges = 0;
    for (Edge edge : edges) {
        if (edge.coord1.y <= coord.y && doesEdgeContainX(edge, coord.x)) {
            // If we did the 'hitsCoordsOnWayToZeroY()' check,
            // it should not be possible for a parallel edge
            // to be encountered here, but we check for sanity.
            if (areEdgesPerpendicular(edge, {{coord.x, 0}, {coord.x, coord.y}})) {
                numEdges++;
            }
        }
    }

    return numEdges; 
}

bool isPointInsidePolygon(std::vector<Coords> coords, Coords coord) {
    std::vector<Edge> edges = convertCoordsToEdges(coords);    
    int borderCrossings = 0;
    if (!hitsCoordOnWayToZeroX(coords, coord)) {
        borderCrossings = getNumEdgesToZeroX(edges, coord);
    } else if (!hitsCoordOnWayToZeroY(coords, coord)) {
        borderCrossings = getNumEdgesToZeroY(edges, coord);
    } else {
        std::cout << "ERROR: Neither x nor y worked for ray casting\n";
    }

    return borderCrossings % 2 != 0;
}

bool rectangleIsCompletelyWithinPolygon(std::vector<Coords> coords, int x, int y) {
    // This does not include the 'H'-shaped polygon.
    Coords corner1 = coords[x];
    Coords corner2{coords[x].x, coords[y].y};
    Coords corner3 = coords[y];
    Coords corner4{coords[y].x, coords[x].y};     

#ifdef DEBUG
    std::cout << "Corners: ";
    std::cout << "{" << corner1.x << ", " << corner1.y << "}, ";
    std::cout << "{" << corner2.x << ", " << corner2.y << "}, ";
    std::cout << "{" << corner3.x << ", " << corner3.y << "}, ";
    std::cout << "{" << corner4.x << ", " << corner4.y << "}\n";
    
    std::cout << "isCoordInAnyEdge corner2: " << isCoordInAnyEdge(coords, corner2) << '\n';
    std::cout << "isCoordInAnyEdge corner4: " << isCoordInAnyEdge(coords, corner4) << '\n';
    std::cout << "isPointInsidePolygon corner 2: " << isPointInsidePolygon(coords, corner2) << '\n';
    std::cout << "isPointInsidePolygon corner 4: " << isPointInsidePolygon(coords, corner4) << '\n';
#endif

    // Check if the two new corners are in an edge, if not, check if they are inside the polygon.
    if ((!isCoordInAnyEdge(coords, corner2) && !isPointInsidePolygon(coords, corner2))
            || (!isCoordInAnyEdge(coords, corner4) && !isPointInsidePolygon(coords, corner4))) {
        return false;
    }

    // Check if any edges cross the rectangle.
    return !doesAnyEdgeCrossRectangle(coords, x, y);
}
