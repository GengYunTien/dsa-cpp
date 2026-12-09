#include <vector>
#include <unordered_map>
using namespace std;

// Solution: Bucket Sort
// - count frequency of each number with hashmap
// - buckets[i] stores all numbers that appear exactly i times
// - scan buckets from highest frequency to lowest, collect k elements
// Time Complexity: O(n)
// Space Complexity: O(n)
vector<int> topKFrequent(vector<int>& nums, int k) {
    unordered_map<int, int> m;
    m.reserve(nums.size());
    for (int i = 0; i < nums.size(); i++) {
        m[nums[i]]++;
    }

    vector<vector<int>> buckets(nums.size() + 1);
    for (auto& e : m) {
        buckets[e.second].push_back(e.first);
    }

    vector<int> res;
    for (int i = nums.size(); i >= 1; i--) {
        for (int j : buckets[i]) {
            res.push_back(j);
            if (res.size() == k) {
                return res;
            }
        }
    }
    return res;
}