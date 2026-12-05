#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;

vector<int> parent(2500);
vector<string> value(2500, "");

int find(int u){
    // root가 자기 자신인 경우
    if(u == parent[u]) return u;
    
    // root 찾기
    return find(parent[u]); 
}

void merge(int u, int v){
    // 각자의 root 찾기
    int ru = find(u);
    int rv = find(v);
    
    // if. root가 같은 경우 이미 같은 셀
    if(ru == rv) return;
    
    // ru가 empty인 경우 값 모으기
    if(value[ru].empty()){
        value[ru] = value[rv]; 
    }
    
    // else. root가 다른 경우 연결하기. 
    parent[rv] = ru;
}

void unmerge(int u){
    // root 찾기
    
    int r = find(u);
    string rv = value[r];
    
    // root가 같은 항목 모으기
    vector<int> list;
    for(int i = 0; i < 2500; i++){
        if(find(i) == r) list.push_back(i);
    }
    
    // 되돌리기
    for(int n: list){
        parent[n] = n;
        value[n] = "";
    }
    
    // 지정칸에 값 부여
    value[u] = rv;
}

void update(int u, string s){
    // 항상 root를 찾아서 update
    value[find(u)] = s;
}

void replace(string s1, string s2){
    for(int i = 0; i < 2500; i++){
        if(value[i] == s1) value[i] = s2; 
    }
}

vector<string> solution(vector<string> commands) {
    vector<string> answer;
    for(int i = 0; i < 2500; i++) parent[i] = i;
    
    for(string s : commands){
        vector<string> words;
        string w;
        stringstream ss(s);
        
        while(ss >> w) words.push_back(w);
        
        if(words[0] == "UPDATE"){
            if(words.size() == 4){
                int r = stoi(words[1]);
                int c = stoi(words[2]);
                int index = (r - 1) * 50 + (c - 1);
                
                update(index, words[3]);
            }
            else {
                replace(words[1], words[2]);
            }
        }
        else if(words[0] == "MERGE"){
            int r1 = stoi(words[1]);
            int c1 = stoi(words[2]);
            int r2 = stoi(words[3]);
            int c2 = stoi(words[4]);
            int index1 = (r1 - 1) * 50 + (c1 - 1);
            int index2 = (r2 - 1) * 50 + (c2 - 1);
            
            merge(index1, index2);
        }
        else if(words[0] == "UNMERGE"){
            int r = stoi(words[1]);
            int c = stoi(words[2]);
            int index = (r - 1) * 50 + (c - 1);
            
            unmerge(index);
        }
        else if(words[0] == "PRINT"){
            int r = stoi(words[1]);
            int c = stoi(words[2]);
            int index = (r - 1) * 50 + (c - 1);
            
            string ps = value[find(index)];
            if(ps == "") ps = "EMPTY";
            answer.push_back(ps);
        }
    }
    return answer;
}