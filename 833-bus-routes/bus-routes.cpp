class Solution {
public:
    int numBusesToDestination(vector<vector<int>>& routes, int source, int target) {
          if (source == target) return 0;

        // Map each bus stop to the indices of all bus routes that visit it
        unordered_map<int, vector<int>> stopToRoutes;
        for (int i = 0; i < routes.size(); ++i) {
            for (int stop : routes[i]) {
                stopToRoutes[stop].push_back(i);
            }
        }

        // If source or target doesn't exist in any route, it's unreachable
        if (!stopToRoutes.count(source) || !stopToRoutes.count(target)) {
            return -1;
        }

        queue<int> q;
        unordered_set<int> visitedRoutes;
        unordered_set<int> visitedStops;

        // Initialize BFS with all routes that pass through the source stop
        for (int route : stopToRoutes[source]) {
            q.push(route);
            visitedRoutes.insert(route);
        }
        visitedStops.insert(source);

        int buses = 1;

        while (!q.empty()) {
            int size = q.size();
            while (size--) {
                int currRoute = q.front();
                q.pop();

                // Check every stop along the current bus route
                for (int stop : routes[currRoute]) {
                    if (stop == target) {
                        return buses;
                    }

                    // Skip stops we have already expanded to prevent TLE
                    if (visitedStops.count(stop)) continue;
                    visitedStops.insert(stop);

                    // Add all unvisited connecting routes at this stop
                    for (int nextRoute : stopToRoutes[stop]) {
                        if (!visitedRoutes.count(nextRoute)) {
                            visitedRoutes.insert(nextRoute);
                            q.push(nextRoute);
                        }
                    }
                }
            }
            buses++;
        }

        return -1;
    }
};