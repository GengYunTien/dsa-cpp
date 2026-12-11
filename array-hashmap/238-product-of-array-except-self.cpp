#include <vector>
using namespace std;


// Solution: prefix product + suffix product
// - first pass: ans[i] = product of all elements to the left of i
// - second pass: multiply ans[i] by the product of all elements to the right of i
// - use a single variable `right` to accumulate the suffix product
// Time Complexity: O(n)
// Space Complexity: O(1) - not counting the output array
vector<int> productExceptSelf(vector<int>& nums) {
    vector<int> ans(nums.size(), 1);
    for (int i = 1; i < nums.size(); i++) {
        ans[i] = ans[i - 1] * nums[i - 1];
    }

    int right = 1;
    for (int i = nums.size() - 1; i >= 0; i--) {
        ans[i] *= right;
        right *= nums[i];
    }
    return ans;
}