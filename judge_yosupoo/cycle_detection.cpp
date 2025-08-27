#include<bits/stdc++.h>

using namespace std;

struct Edge {
    int from , to;
};

pair<bool , vector< pair<int , int> > > undirected_cycle (int n , vector<Edge> edges) {
    vector< vector< pair<int , int> > > adj(n);
    for (int i = 0; i < edges.size(); i++) {
        Edge e = edges[i];
        adj[e.from].push_back({e.to , i});
        adj[e.to].push_back({e.from , i}); // undirected

    }
    bool exists = 0;
    vector< pair<int , int> > cycle;

    vector< bool > visited(n , 0);
    vector< int > node_stack , edge_stack;
    function <void(int , int)> dfs = [&](int node , int through) {
        visited[node] = 1;
        node_stack.push_back(node);
        for (auto &[to , index] : adj[node]) {
            
            
            if (index != through) {
                if (!visited[to]) {
                    edge_stack.push_back(index);
                    dfs(to , index);
                    
                    edge_stack.pop_back();
                }
                else if (exists == 0) {
                    
                    edge_stack.push_back(index);
                    // cerr << node_stack.back() << ' '<< to << '\n';
                    int i;
                    for (i = 0; node_stack[node_stack.size()-i-1] != to; i++) {
                        cycle.push_back({node_stack[node_stack.size()-i-1] , edge_stack[edge_stack.size()-i-1]});
                    }
                    cycle.push_back({node_stack[node_stack.size()-i-1] , edge_stack[edge_stack.size()-i-1]});

                    // cerr << cycle.size();
                    exists = 1;
                    reverse(cycle.begin() , cycle.end());
                }

            }

        }
        node_stack.pop_back();
    };
   
    for (int i = 0; i < n; i++) {
        if (!visited[i]) dfs(i , -1);
    }
    
    return make_pair(exists , cycle);
}

int main () {

    // freopen("../../input.txt" , "r" , stdin);

    int n , m; cin >> n >> m;
    
    vector< Edge > edges;
    for (int i = 0; i < m; i++) {
        int to , from; cin >> to >> from;
        edges.push_back({to , from});
    }
    auto ans = undirected_cycle(n , edges);
  
    if (ans.first) {
        cout << ans.second.size() << '\n';
        for (auto [node , edge] : ans.second) cout << node << ' ';
        cout << '\n';
        for (auto [node , edge] : ans.second) cout << edge << ' ';
        cout << '\n';
    }
    else { cout << "-1\n"; }

    return 0;
}