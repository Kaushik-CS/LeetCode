
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        
        bool canReplace[128][128] = {};

        // Store all allowed replacements
        for (auto &m : mappings) {
            canReplace[m[0]][m[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Try every possible starting position
        for (int i = 0; i <= n - m; i++) {
            
            bool match = true;

            for (int j = 0; j < m; j++) {
                
                if (s[i + j] == sub[j]) {
                    continue;
                }

                if (!canReplace[sub[j]][s[i + j]]) {
                    match = false;
                    break;
                }
            }

            if (match) return true;
        }

        return false;
    }
};