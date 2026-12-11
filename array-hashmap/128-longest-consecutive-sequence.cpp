#include <vector>
#include <unordered_set>
#include <algorithm>
using namespace std;

// Solution: HashSet, only start counting from the beginning of a sequence
// - put all numbers in a hashset for O(1) lookup
// - a number n is a sequence start only if (n - 1) is not in the set
// - from each start, count upward while (currNum + 1) exists
// - each element is visited at most twice (once in loop, once in while)
// Time Complexity: O(n)
// Space Complexity: O(n)
int longestConsecutive(vector<int>& nums) {
    unordered_set<int> s;
    s.reserve(nums.size());
    for (int n : nums) {
        s.insert(n);
    }

    int longestSeq = 0;
    for (int n : s) {
        if (!s.count(n - 1)) {
            int currNum = n;
            int currSeq = 1;
            while (s.count(currNum + 1)) {
                currNum++;
                currSeq++;
            }
            longestSeq = max(longestSeq, currSeq);
        }
    }
    return longestSeq;
}