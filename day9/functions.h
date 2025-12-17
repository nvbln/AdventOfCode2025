#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include <vector>

struct Coords {
    long x;
    long y;

    bool operator==(const Coords& other) const {
        return x == other.x && y == other.y;
    }
};

struct Edge {
    Coords coord1;
    Coords coord2;
};

Coords getCoordsFromString(std::string str);

long getSurfaceAreaOfTwoCoords(Coords coords1, Coords coords2);

std::vector<Coords> findCoordsOnCurrentX(std::vector<Coords> coords, int x);

std::vector<Coords> findCoordsOnCurrentY(std::vector<Coords> coords, int y);

std::vector<Edge> convertCoordsToEdges(std::vector<Coords> coords);

bool doesAnyEdgeCrossRectangle(std::vector<Coords> coords, int x, int y);

bool doesEdgeContainX(Edge edge, int x);

bool doesEdgeContainY(Edge edge, int y);

bool areEdgesPerpendicular(Edge edge1, Edge edge2);

bool doesEdgeCrossRectangle(std::vector<Edge> rectangleEdges, Edge edge);

bool edgeIsOnTopOfEdge(std::vector<Edge> edges, Edge probeEdge, int x1, int x2, int y1, int y2);

bool isCoordInEdge(Edge edge, Coords coord);

bool isCoordInAnyEdge(std::vector<Coords> edges, Coords coord);

bool hitsCoordOnWayToZeroX(std::vector<Coords> coords, Coords originCoord);

bool hitsCoordOnWayToZeroY(std::vector<Coords> coords, Coords originCoord);

int getNumEdgesToZeroX(std::vector<Edge> edges, Coords coord);

int getNumEdgesToZeroY(std::vector<Edge> edges, Coords coord);

bool isPointInsidePolygon(std::vector<Coords> coords, Coords coord);

bool rectangleIsCompletelyWithinPolygon(std::vector<Coords> coords, int x, int y);

#endif
