#include <vector>
#include <string>
#include <unordered_map>
using namespace std;

// Solution: character count as hashmap key
// - count frequency of each letter (a-z) in the string
// - anagrams have the same frequency table, so they share the same key
// - no sorting needed
// Time Complexity: O(n * k) - n is number of strings, k is max string length
// Space Complexity: O(n * k)
vector<vector<string>> groupAnagrams(vector<string>& strs) {
    unordered_map<string, vector<string>> m;
    for (string& s : strs) {
        vector<int> count(26, 0);
        for (char c : s) {
            count[c - 'a']++;
        }

        // convert count array to a string key, e.g. "1#0#0#2#..."
        string key;
        for (int i = 0; i < 26; i++) {
            key += to_string(count[i]) + '#';
        }
        m[key].push_back(s);
    }

    vector<vector<string>> res;
    for (auto& e : m) {
        res.push_back(e.second);
    }
    return res;
}