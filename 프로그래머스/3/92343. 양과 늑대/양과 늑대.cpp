#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int answer = 0;

void dfs(vector<int>& info, vector<vector<int>>& tree,
         int s, int w, vector<int> v){
    // answer
    answer = max(answer, s);
    
    for(int i = 0; i < v.size(); i++){
        int ns = s, nw = w;
        int node = v[i];
        if(info[node] == 0) ns++;
        else {
            if(nw + 1 < ns) nw++;
            else continue;
        }
        
        vector<int> next = v;
        next.erase(next.begin() + i);
        for(int c : tree[node]) next.push_back(c);
        
        dfs(info, tree, ns, nw, next);
    }
}

int solution(vector<int> info, vector<vector<int>> edges) {
    vector<vector<int>> tree(info.size());
    
    for(auto& e : edges){
        tree[e[0]].push_back(e[1]);
    }
    dfs(info, tree, 1, 0, tree[0]);
    return answer;
}