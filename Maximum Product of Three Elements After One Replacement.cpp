class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        ranges::nth_element(nums, nums.begin() + 1, greater{}, [](int x){ return abs(x); });
        return abs(100000LL * nums[0] * nums[1]);
    }
};