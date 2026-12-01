#include <string>
#include <vector>
#include <algorithm>
#include <stdio.h>

using namespace std;

int precent[4] = {10, 20, 30, 40};
vector<int> answer;
vector<pair<int, int>> v;
vector<int> rate;

void dfs(vector<vector<int>>& users, vector<int>& emoticons, int depth){
    if(depth == emoticons.size()){
        int user = 0;
        int total = 0;
        
        for(int i = 0; i < users.size(); i++){
            int sales = 0;
            for(int j = 0; j < emoticons.size(); j++){
                int price = emoticons[j] * (100 - rate[j]) / 100;
                if(users[i][0] <= rate[j]){
                    sales += price;
                    
                    if(sales >= users[i][1]){
                        sales = 0;
                        user++;
                        break;
                    }
                }
            }
            if(sales != 0) total += sales;
        }
        v.push_back({user, total});
        return;
    }
    
    for(int r : precent){
        rate[depth] = r;
        dfs(users, emoticons, depth + 1);
    }
}

vector<int> solution(vector<vector<int>> users, vector<int> emoticons) {
    answer.assign(2, 0);
    rate.assign(emoticons.size(), 0);
    
    dfs(users, emoticons, 0);
    
    for(auto& q : v){
        if(answer[0] < q.first){
            answer[0] = q.first;
            answer[1] = q.second;
        }
        else if(answer[0] == q.first && answer[1] < q.second){
            answer[1] = q.second;
        }
    }
    return answer;
}