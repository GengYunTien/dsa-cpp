#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;

// Solution: sorted string as hashmap key
// - anagrams become identical after sorting their characters
// - use the sorted string as key to group anagrams together
// Time Complexity: O(n * k log k) - n is number of strings, k is max string length
// Space Complexity: O(n * k)
vector<vector<string>> groupAnagrams(vector<string>& strs) {
    unordered_map<string, vector<string>> m;
    for (const string& s : strs) {
        string key = s;
        sort(key.begin(), key.end());
        m[key].push_back(s);
    }

    vector<vector<string>> res;
    for (auto& e : m) {
        res.push_back(e.second);
    }
    return res;
}