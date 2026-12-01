#include <string>
#include <vector>
#include <iostream>

using namespace std;

vector<int> solution(int n, int s) {
    vector<int> answer;
    
    int now = 0;
    for(int i = n; i > 0; i--){
        now = s / i;
        
        // 작은 수 부터 계산, 무조건 0이 최우선으로 나옴
        if(now == 0){
            answer.push_back(-1);
            return answer;
        }
        
        answer.push_back(now);
        s -= now;
    }
    
    return answer;
}