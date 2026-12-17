
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<long long> diff(n - 1);
        vector<int> left(n - 1, 1);
        vector<int> right(n - 1, 1);

        for (int i = 0; i < n - 1; i++) {
            diff[i] = (long long)nums[i + 1] - nums[i];
        }

        // Consecutive equal differences from the left
        for (int i = 1; i < n - 1; i++) {
            if (diff[i] == diff[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Consecutive equal differences from the right
        for (int i = n - 3; i >= 0; i--) {
            if (diff[i] == diff[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        // Extend an existing arithmetic subarray
        int ans = 2;

        for (int i = 0; i < n - 1; i++) {
            ans = max(ans, left[i] + 1);
        }

        ans = min(n, ans + 1);

        // Try replacing each internal element
        for (int i = 1; i < n - 1; i++) {

            long long d = (long long)nums[i + 1] - nums[i - 1];

            if (d % 2 != 0) continue;

            d /= 2;

            int l = 0, r = 0;

            if (i >= 2 && diff[i - 2] == d) {
                l = left[i - 2];
            }

            if (i + 2 < n && diff[i + 1] == d) {
                r = right[i + 1];
            }

            ans = max(ans, l + r + 3);
        }

        return min(ans, n);
    }
};
