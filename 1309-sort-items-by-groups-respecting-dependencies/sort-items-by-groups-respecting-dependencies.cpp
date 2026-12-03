
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign a unique group to every ungrouped item
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Graphs and indegree arrays
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build both graphs
        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                // Item dependency
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // Group dependency (only across different groups)
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort of items
        auto topoSort = [](vector<vector<int>>& graph,
                           vector<int>& indegree,
                           vector<int>& nodes) {

            queue<int> q;

            for (int node : nodes) {
                if (indegree[node] == 0) {
                    q.push(node);
                }
            }

            vector<int> result;

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                result.push_back(u);

                for (int v : graph[u]) {
                    indegree[v]--;

                    if (indegree[v] == 0) {
                        q.push(v);
                    }
                }
            }

            return result;
        };

        // Sort all items
        vector<int> allItems(n);
        iota(allItems.begin(), allItems.end(), 0);

        vector<int> sortedItems =
            topoSort(itemGraph, itemIndegree, allItems);

        if (sortedItems.size() != n) {
            return {};
        }

        // Sort all groups
        vector<int> allGroups(m);
        iota(allGroups.begin(), allGroups.end(), 0);

        vector<int> sortedGroups =
            topoSort(groupGraph, groupIndegree, allGroups);

        if (sortedGroups.size() != m) {
            return {};
        }

        // Group items according to their group
        vector<vector<int>> groupedItems(m);

        for (int item : sortedItems) {
            groupedItems[group[item]].push_back(item);
        }

        // Construct final answer using group ordering
        vector<int> answer;

        for (int g : sortedGroups) {
            for (int item : groupedItems[g]) {
                answer.push_back(item);
            }
        }

        return answer;
    }
};
