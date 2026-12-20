class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        auto cal = [&] {
            long long ret = 0;
            vector<int> stack = {-1};
            for (int r = 0; r <= n; ++r) {
                while (stack.size() > 1 && (r == n || nums[stack.back()] <= nums[r])) {
                    int i = stack.back();
                    stack.pop_back();
                    int l = stack.back();
                    ret += 1LL * nums[i] * (i - l) * (r - i);
                }
                stack.push_back(r);
            }
            return ret;
        };
        long long sum = cal();
        ranges::transform(nums, nums.begin(), negate());
        return sum + cal();
    }
};