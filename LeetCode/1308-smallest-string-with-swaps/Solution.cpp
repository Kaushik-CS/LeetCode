
class Solution {
public:
    vector<int> parent;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    void unite(int a, int b) {
        int pa = find(a);
        int pb = find(b);

        if (pa != pb) {
            parent[pa] = pb;
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {

        int n = s.size();
        parent.resize(n);

        // Step 1: Initialize DSU
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Step 2: Connect indices
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 3: Group characters by root
        unordered_map<int, vector<char>> groups;

        for (int i = 0; i < n; i++) {
            int root = find(i);
            groups[root].push_back(s[i]);
        }

        // Step 4: Sort each group in descending order
        for (auto &g : groups) {
            sort(g.second.rbegin(), g.second.rend());
        }

        // Step 5: Build the smallest string
        string result = "";

        for (int i = 0; i < n; i++) {
            int root = find(i);

            result += groups[root].back();
            groups[root].pop_back();
        }

        return result;
    }
};