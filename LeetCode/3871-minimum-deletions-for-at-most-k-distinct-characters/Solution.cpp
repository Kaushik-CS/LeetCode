
class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);

        for (char c : s) {
            freq[c - 'a']++;
        }

        sort(freq.begin(), freq.end());

        int distinct = 0;
        for (int f : freq) {
            if (f > 0) distinct++;
        }

        int deletions = 0;

        for (int i = 0; i < 26 && distinct > k; i++) {
            if (freq[i] > 0) {
                deletions += freq[i];
                distinct--;
            }
        }

        return deletions;
    }
};
