#include<bits/stdc++.h>

using namespace std;

struct Edge {
    int from , to;
};

vector<int> scc_incremental (int n , vector< Edge > &edges , vector<int> &x) {
    vector< multiset<int> > adj(n);
    vector<int> sum_comp = x;
    const int MOD = 998244353;
    vector<int> visited(n , 0);

    function< vector<vector<int> > () > find_scc = [&] () {
        
        function< void(int) > dfs1 = [&] (int nod) {
            
        };
    };

    function<void (int , int)> divide = [&] (int left , int right) {

    };

}

int main () {

    return 0;
}