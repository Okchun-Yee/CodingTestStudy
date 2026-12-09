#include <string>
#include <vector>
#include <sstream>
#include <map>

#include <stdio.h>

using namespace std;

map<string, vector<int>> table;

void infoparsing(vector<string>& data){    
    for(string s : data){
        vector<string> words;
        stringstream ss(s);
        string w; 
        while(ss >> w) words.push_back(w);
        int score = stoi(words[4]);
        
        string f[4] = {words[0], words[1], words[2], words[3]};
        
        // 가능한 키 조합은 16개 2^4
        for(int m = 0; m < 16; m++){
            string key = "";
            for(int i = 0; i < 4; i++){
                // m & (1 << i) 일때 i 번째 자리에 "-" 삽입
                if(m & (1 << i)) key += "-";
                else key += f[i];
            }
            table[key].push_back(score);
        }
    }
}

vector<int> solution(vector<string> info, vector<string> query) {
    vector<int> answer;
    
    infoparsing(info);
    
    for(string s : query){
        stringstream ss(s);
        vector<string> words;
        string w;
        while(ss >> w){
            if(w == "and") continue;
            
            words.push_back(w);
        }
        string key = words[0] + words[1] + words[2] + words[3];
        int score = stoi(words[4]);
        
        int cnt = 0;
        for(int x : table[key]){
            if(x >= score) cnt++;
        }
        
        answer.push_back(cnt);
    }
    
    
    return answer;
}