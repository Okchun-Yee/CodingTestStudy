#include <string>
#include <vector>
#include <stack>
#include <stdio.h>

using namespace std;

int solution(vector<int> order) {
    int answer = 0;
    
    stack<int> sub;
    
    int target = 0;
    
    for(int i = 1; i <= order.size(); i++){
        sub.push(i);
        
        while(!sub.empty() && sub.top() == order[target]){
            target++;
            sub.pop();
        }
    }
    
    answer = target;
    return answer;
}