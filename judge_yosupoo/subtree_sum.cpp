#include<bits/stdc++.h>

using namespace std;

template<typename T> // T should support an equivalent of addition and subtraction
struct Aib {
    int n;
    vector<T> aib;
    Aib (int _n) : n(_n) {
        aib.resize(n+1 , 0);
    }

    Aib (int _n , vector<int> initial_values) : n(_n) {
        aib.resize(n+1 , 0);
        for (int i = 0; i < n; i++) {
            update(i+1 , initial_values[i]);
        }
    }

    void update (int pos , T val) {
        for (int i = pos; i <= n; i += (i & -i)) {
            aib[i] += val;
        }
    }

    T prefix_sum (int r) {
        T sum = 0;
        for (int i = r; i > 0; i -= (i & -i)) {
            sum += aib[i];
        }
        
        return sum;
    }

    T query (int l , int r) {
        return prefix_sum(r) - prefix_sum(l-1);
    }

    void print () {
        for (int i = 1; i <= n; i++) {
            cerr << prefix_sum(i) << ' ';
        } cerr << '\n';
    }

};

// [node->pos , [in , out]]
pair<vector<int> , vector<int> > liniarize_tree (int n , vector< vector<int> > adj) {
    int _time = 0;
    
    vector<int> in(n+1 , 0) , out(n+1 , 0);

    function<void(int , int)> dfs = [&] (int nod , int par) {
        in[nod] = ++_time;
        for (auto &to : adj[nod]) {
            if (to != par) dfs(to , nod);
        }
        out[nod] = _time;
    };

    dfs(1, 0);
    return make_pair(in , out);
}

int main () {

    // freopen("../../input.txt" , "r" , stdin);

    int n , q; cin >> n >> q;
    vector<int> a(n);
    vector< vector<int> > adj(n+1);
    for (auto &x : a) cin >> x;
    for (int i = 2; i <= n; i++) {
        int p; cin >> p;
        p++;
        adj[p].push_back(i);
    }

    auto [in , out] = liniarize_tree(n , adj);

    Aib<long long> aib(n);
    for (int i = 1; i <= n; i++) {
        aib.update(in[i] , a[i-1]);
    }
    
    while (q--){
        int type , u; cin >> type >> u;
        u++;
        if (type == 0) {
            int x; cin >> x;
            aib.update(in[u] , x);
        }
        else {
            cout << aib.query(in[u] , out[u]) << '\n';
        }
    }


    return 0;
}