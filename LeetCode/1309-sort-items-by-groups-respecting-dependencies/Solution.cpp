
class Solution {
public:

    vector<int> topoSort(
        vector<vector<int>>& adj,
        vector<int>& indegree
    ) {
        queue<int> q;

        for (int i = 0; i < adj.size(); i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            order.push_back(node);

            for (int nei : adj[node]) {
                indegree[nei]--;

                if (indegree[nei] == 0) {
                    q.push(nei);
                }
            }
        }

        if (order.size() != adj.size()) {
            return {};
        }

        return order;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {

        // Step 1: Give ungrouped items unique groups
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Step 2: Create two graphs
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Step 3: Build both graphs
        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                // Item dependency: prev -> i
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // Group dependency
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 4: Topologically sort groups
        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree);

        if (groupOrder.empty()) {
            return {};
        }

        // Step 5: Topologically sort items
        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree);

        if (itemOrder.empty()) {
            return {};
        }

        // Step 6: Collect sorted items by group
        vector<vector<int>> orderedGroups(m);

        for (int item : itemOrder) {
            orderedGroups[group[item]].push_back(item);
        }

        // Step 7: Build final answer
        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : orderedGroups[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};