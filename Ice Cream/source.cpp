	#include<iostream>
	#include<map>
	#include<vector>

	using namespace std;

	#define ABS(x) (((x) > 0) ? (x) : -(x))

	static const int GRID_SIZE = 1'000'000;
	static const int MAX_ICECREAM_TRUCK = 100;
	static const int MAX_CUSTOMERS = 10'000;

	static const long long PENALTY = 10'000'000'000'000LL;

	struct Coordinate
	{
		int y, x;

		int operator-(Coordinate& C)
		{
			return ABS(C.x - x) + ABS(C.y - y);
		}
	};

	struct Customer
	{
		Coordinate Start;
		Coordinate End;
	};

	extern bool Assign_Customer_To_Truck(int TruckID, int CustomerSize, int CustomerIDs[]);
	///////////////////////////////////////////////////////////////////////////////
#include<bits/stdc++.h>
using namespace std;
void Implement(int GRID_SIZE, int TruckCnt, Coordinate TruckList[], int CustomerCnt, Customer CustomerList[])
{
    static int assigned[MAX_ICECREAM_TRUCK][MAX_CUSTOMERS];
    static int assignedSize[MAX_ICECREAM_TRUCK];
    for (int t = 0; t < TruckCnt; t++) assignedSize[t] = 0;

    // Step 1: Build truck network (complete graph)
    vector<vector<long long>> dist(TruckCnt, vector<long long>(TruckCnt, 1e18));
    for (int i = 0; i < TruckCnt; i++) {
        dist[i][i] = 0;
        for (int j = i + 1; j < TruckCnt; j++) {
            long long d = TruckList[i] - TruckList[j];
            dist[i][j] = dist[j][i] = d;
        }
    }

    // Step 2: Dijkstra from each truck
    vector<vector<long long>> shortest(TruckCnt, vector<long long>(TruckCnt, 1e18));
    for (int src = 0; src < TruckCnt; src++) {
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
        pq.push({0, src});
        shortest[src][src] = 0;
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > shortest[src][u]) continue;
            for (int v = 0; v < TruckCnt; v++) {
                if (u == v) continue;
                long long newDist = d + dist[u][v];
                if (newDist < shortest[src][v]) {
                    shortest[src][v] = newDist;
                    pq.push({newDist, v});
                }
            }
        }
    }

    // Step 3: Network-aware customer assignment
    for (int c = 0; c < CustomerCnt; c++) {
        int bestTruck = 0;
        long long minDist = 1e18;

        for (int t = 0; t < TruckCnt; t++) {
            long long direct = TruckList[t] - CustomerList[c].Start;
            long long bestNetworkDist = direct;

            // consider network via other trucks
            for (int u = 0; u < TruckCnt; u++) {
                if (u == t) continue;
                long long viaDist = shortest[u][t] + (TruckList[u] - CustomerList[c].Start);
                if (viaDist < bestNetworkDist)
                    bestNetworkDist = viaDist;
            }

            if (bestNetworkDist < minDist) {
                minDist = bestNetworkDist;
                bestTruck = t;
            }
        }

        assigned[bestTruck][assignedSize[bestTruck]++] = c;
    }

    // Step 4: Greedy nearest-next ordering per truck
    vector<vector<int>> truckCusts(TruckCnt);
    for (int t = 0; t < TruckCnt; t++) {
        vector<int> remaining(assigned[t], assigned[t]+assignedSize[t]);
        vector<int> order;
        vector<bool> used(remaining.size(), false);
        Coordinate pos = TruckList[t];

        for (int k = 0; k < (int)remaining.size(); k++) {
            int bestIdx = -1, bestDist = 1e9;
            for (int i = 0; i < (int)remaining.size(); i++) {
                if (used[i]) continue;
                int custID = remaining[i];
                int dist = CustomerList[custID].Start - pos;
                if (dist < bestDist) {
                    bestDist = dist;
                    bestIdx = i;
                }
            }
            used[bestIdx] = true;
            int custID = remaining[bestIdx];
            order.push_back(custID);
            pos = CustomerList[custID].End;
        }
        truckCusts[t] = order;
    }

    // Step 5: Register assignments
    for (int t = 0; t < TruckCnt; t++) {
        if (!truckCusts[t].empty())
            Assign_Customer_To_Truck(t, truckCusts[t].size(), truckCusts[t].data());
    }
}
