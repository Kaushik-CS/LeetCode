
class Solution {
    using ll = long long;
    using i128 = __int128_t;

    struct Line {
        ll m, b;

        i128 eval(ll x) const {
            return (i128)m * x + b;
        }
    };

    // Remove redundant lines.
    bool bad(Line a, Line b, Line c) {
        return (i128)(b.b - a.b) * (b.m - c.m)
             >= (i128)(c.b - b.b) * (a.m - b.m);
    }

public:
    long long minimumCost(vector<int>& nums,
                          vector<int>& cost, int k) {
        int n = nums.size();

        vector<ll> P(n + 1, 0), Q(n + 1, 0);

        for (int i = 0; i < n; i++) {
            P[i + 1] = P[i] + nums[i];
            Q[i + 1] = Q[i] + cost[i];
        }

        const ll INF = LLONG_MAX / 4;

        vector<ll> prev(n + 1, INF);
        vector<ll> curr(n + 1, INF);

        prev[0] = 0;

        ll ans = INF;

        for (int j = 1; j <= n; j++) {
            fill(curr.begin(), curr.end(), INF);

            deque<Line> hull;

            for (int i = j; i <= n; i++) {

                // Add the previous DP state.
                int p = i - 1;

                if (prev[p] != INF) {
                    Line nw = {-Q[p], prev[p]};

                    while (hull.size() >= 2 &&
                           bad(hull[hull.size() - 2],
                               hull.back(), nw)) {
                        hull.pop_back();
                    }

                    hull.push_back(nw);
                }

                // Query the minimum line.
                ll x = P[i] + 1LL * k * j;

                while (hull.size() >= 2 &&
                       hull[1].eval(x) <= hull[0].eval(x)) {
                    hull.pop_front();
                }

                if (!hull.empty()) {
                    i128 result =
                        (i128)x * Q[i] + hull.front().eval(x);

                    curr[i] = (ll)result;
                }
            }

            ans = min(ans, curr[n]);
            prev.swap(curr);
        }

        return ans;
    }
};
