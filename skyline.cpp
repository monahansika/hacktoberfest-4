#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
using namespace std;

class Solution {
public:
    vector<vector<int>> getSkyline(vector<vector<int>>& buildings) {
        vector<pair<int,int>> events;
        for (auto &b : buildings) {
            events.push_back({b[0], -b[2]}); // start of building, negative height
            events.push_back({b[1], b[2]});  // end of building, positive height
        }

        // Sort by x; if same x, process higher start first, then lower end
        sort(events.begin(), events.end());

        multiset<int> heights = {0}; // ground level
        int prevMax = 0;
        vector<vector<int>> result;

        for (auto &e : events) {
            int x = e.first;
            int h = e.second;

            if (h < 0) {
                heights.insert(-h); // start of building
            } else {
                heights.erase(heights.find(h)); // end of building
            }

            int currMax = *heights.rbegin();
            if (currMax != prevMax) {
                result.push_back({x, currMax});
                prevMax = currMax;
            }
        }

        return result;
    }
};
