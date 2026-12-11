
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();

        int without = 0;
        int with = -1;

        for (char c : t) {
            int oldWithout = without;
            int oldWith = with;

            // Match without using replacement
            if (oldWithout < n && s[oldWithout] == c) {
                without = oldWithout + 1;
            }

            // Match after using replacement
            if (oldWith >= 0 && oldWith < n && s[oldWith] == c) {
                with = max(with, oldWith + 1);
            }

            // Use replacement at the current character
            if (oldWithout < n) {
                with = max(with, oldWithout + 1);
            }
        }

        return without == n || with == n;
    }
};
