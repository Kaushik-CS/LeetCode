
class Solution {
public:
    long long appealSum(string s) {
        vector<int> lastSeen(26, -1);

        long long ans = 0;
        long long current = 0;

        for (int i = 0; i < s.size(); i++) {
            int ch = s[i] - 'a';

            current += i - lastSeen[ch];

            lastSeen[ch] = i;

            ans += current;
        }

        return ans;
    }
};
