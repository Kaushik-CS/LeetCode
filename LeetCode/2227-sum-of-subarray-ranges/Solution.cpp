
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        long long sumMax = 0;
        long long sumMin = 0;

        // Calculate sum of subarray maximums
        stack<int> st;

        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                  (i == n || nums[st.top()] < nums[i])) {

                int mid = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();
                int right = i;

                sumMax += 1LL * nums[mid] *
                          (mid - left) * (right - mid);
            }

            st.push(i);
        }

        while (!st.empty()) st.pop();

        // Calculate sum of subarray minimums
        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                  (i == n || nums[st.top()] > nums[i])) {

                int mid = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();
                int right = i;

                sumMin += 1LL * nums[mid] *
                          (mid - left) * (right - mid);
            }

            st.push(i);
        }

        return sumMax - sumMin;
    }
};
