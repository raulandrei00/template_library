#include<bits/stdc++.h>

using namespace std;

struct Edge {
    int from , to;
};

vector< pair<int , int> > euler_path_undirected (int n , vector< Edge > edges) {

    vector< vector<pair<int , int>> > adj(n); // adj[from] -> [to , edge_index]
    vector<int> indeg(n , 0) , outdeg(n , 0);
    vector< bool > visited(edges.size() , 0);
    
    for (int i = 0; i < edges.size(); i++) {
        Edge e = edges[i];
        adj[e.from].push_back({e.to , i});
        adj[e.to].push_back({e.from , i});
    }

    // this function checks if a collection of disconnected euler cycles and 
    // an optional euler path exists
    function<pair<bool , int>()> check_existence = [&] () {
        int start = 0;
        int odd_deg = 0;
        
        for (int i = 0; i < n; i++) {
            if (adj[i].size() & 1) {
                start = i;
                odd_deg++;
            }
            else if (adj[i].size() && start == 0) {
                start = i;
            }
        
        }

        if (odd_deg == 0 || odd_deg == 2) return make_pair(1 , start);
        else return make_pair(0 , -1);
        
    };

    auto [exists , start] = check_existence();
    // cerr << exists << ' ' << start << '\n';
    if (!exists) return *(new vector<pair<int , int> > (0));

    vector<pair<int , int> > answer;
    vector< pair<int , int> > node_stack; // [node , edge]
    node_stack.push_back({start , -1});
    while (node_stack.size()) {
        auto [crt_node , edge_index] = node_stack.back();
        while (adj[crt_node].size() && visited[adj[crt_node].back().second]) {
            adj[crt_node].pop_back();
        }
        if (adj[crt_node].size() == 0) {
            answer.push_back(make_pair(crt_node , edge_index));
            node_stack.pop_back();
        }
        else {
            auto [to , index] = adj[crt_node].back();
            adj[crt_node].pop_back();
            node_stack.push_back({to , index});
            visited[index] = 1;
        }
    }

    // optional
    // reverse(answer.begin() , answer.end());

    // note that when we reverse "-1" in edges is at the front
    // when we don't reverse it is at the back

    // check if all edges are used in path
    // cerr << answer.size() << '\n';
    if (answer.size() != edges.size()+1) return *(new vector<pair<int , int> > (0));

    return answer;

}

int main () {
    
    // freopen("../../input.txt" , "r" , stdin);

    int t; cin >> t;
    while (t--) {
        int n , m; cin >> n >> m;
        vector< Edge > edges(m);
        for (int i = 0; i < m; i++) {
            int from , to; cin >> from >> to;
            edges[i] = {from , to};
        }

        vector< pair<int , int> > ans = euler_path_undirected(n , edges);

        if (ans.size() == 0) {
            cout << "No\n";
        }
        else {
            cout << "Yes\n";
            for (auto [nod , edge] : ans) {
                cout << nod << ' ';
            } cout << '\n';
            for (int i = 0; i < m; i++) {
                cout << ans[i].second << ' ';
            } cout << '\n';
        }
    }

    return 0;
}