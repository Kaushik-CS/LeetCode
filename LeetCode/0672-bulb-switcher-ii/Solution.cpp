
class Solution {
public:
    int flipLights(int n, int presses) {
        n = min(n, 6);

        set<string> states;

        for (int mask = 0; mask < 16; mask++) {

            int cnt = __builtin_popcount(mask);

            if (cnt > presses) continue;

            if ((presses - cnt) % 2 != 0) continue;

            string s = "";

            for (int i = 1; i <= n; i++) {

                int bulb = 1;

                if (mask & 1) bulb ^= 1;

                if ((mask & 2) && i % 2 == 0)
                    bulb ^= 1;

                if ((mask & 4) && i % 2 == 1)
                    bulb ^= 1;

                if ((mask & 8) && i % 3 == 1)
                    bulb ^= 1;

                s += (bulb ? '1' : '0');
            }

            states.insert(s);
        }

        return states.size();
    }
};
