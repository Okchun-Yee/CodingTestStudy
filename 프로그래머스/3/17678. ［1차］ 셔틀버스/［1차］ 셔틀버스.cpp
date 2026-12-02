#include <string>
#include <vector>
#include <queue>
#include <algorithm>
#include <stdio.h>

using namespace std;

int toTime(string s){
    int h = stoi(s.substr(0, 2));
    int m = stoi(s.substr(3, 2));
    
    return h * 60 + m;
}

string toStr(int n){
    char buf[6];
    sprintf(buf, "%02d:%02d", n / 60, n % 60);
    return string(buf);
}

string solution(int n, int t, int m, vector<string> timetable) {
    string answer = "";
    int start = toTime("09:00");
    int last = start + (t *(n - 1));
    
    queue<int> crew;
    
    // 시간 순서로 정렬
    sort(timetable.begin(), timetable.end());
    
    // 문자열 시간을 정수로 변환
    for(string s : timetable)
        crew.push(toTime(s));
    
    for(int i = 0; i < n; i++){
        int now = start + (i * t);
        int passenger = 0;
        int cnt = 0;
        
        for(int j = 0; j < m; j++){
            if(!crew.empty() && now >= crew.front()){
                passenger = crew.front(); // 마지막 탑승객 시간 기록
                crew.pop();
                cnt++;
            }            
        }
    
        // 항상 마지막 버스 기준으로 탐색
        if(now == last){
            // 정원 미만일때는 가장 마지막 시간에
            if(cnt < m) answer = toStr(last);
            // 정원 초과일 때는 마지막 탑승객 - 1
            else if(cnt == m){
                answer = toStr(passenger - 1);
            }
        }
    }
    
    
    return answer;
}