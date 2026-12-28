
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> diff(n + 1, 0);

        // Step 1: Apply existing bulb coverage using difference array
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        // Step 2: Build visibility array
        vector<bool> visible(n, false);
        int active = 0;

        for (int i = 0; i < n; i++) {
            active += diff[i];
            visible[i] = (active > 0);
        }

        // Step 3: Greedily cover uncovered positions
        int ans = 0;
        int i = 0;

        while (i < n) {
            if (visible[i]) {
                i++;
            } else {
                ans++;

                // New bulb covers i, i+1 and i+2
                i += 3;
            }
        }

        return ans;
    }
};
