class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size(), ans = 0;
        long long total = ranges::fold_left(nums, 0LL, plus{}), mn = LLONG_MAX, left = 0;
        for (int i = 0; i < n; ++i) {
            left += nums[i];
            long long diff = abs(left / (i + 1) - (total - left) / max(n - i - 1, 1));
            if (diff < mn)  mn = diff, ans = i;
        }
        return ans;
    }
};