#include <iostream>
#include <vector>

int beamTrace(std::vector<std::vector<char>> &map, int i, int j) {
    if (i >= map.size() || j >= map[0].size() || j < 0 || map[i][j] == '|') {
        // Couldn't create a beam, so 0 is returned.
        return 0;
    }

    while (i < map.size()) {
        if (map[i][j] == '^') {
            int left = 0;
            int right = 0;

            if (j - 1 >= 0 && map[i][j-1] != '|') {
                left = beamTrace(map, i, j - 1);
            }
            if (j + 1 < map[i].size() && map[i][j+1] != '|') {
                right = beamTrace(map, i, j + 1);
            }

            return left + right + 1;
        }

        // Another beam already passed by here, so we can skip it.
        if (map[i][j] == '|') {
            return 0;
        }

        if (map[i][j] == '.') {
            map[i][j] = '|';
        }

        i++;
    }

    return 0;
}

long beamTrace2(std::vector<std::vector<char>> map, std::vector<std::vector<long>> &pathTrackedMap, int i, int j) {
    if (i >= map.size() || j >= map[0].size() || j < 0) {
        // Couldn't create a beam, so 0 is returned.
        return 0;
    }

    while (i < map.size()) {
        if (map[i][j] == '^') {
            if (pathTrackedMap[i][j] != -1) {
                return pathTrackedMap[i][j];
            }

            long left = beamTrace2(map, pathTrackedMap, i, j - 1);
            long right = beamTrace2(map, pathTrackedMap, i, j + 1);

            pathTrackedMap[i][j] = left + right;

            return left + right;
        }

        i++;
    }

    return 1;
}
