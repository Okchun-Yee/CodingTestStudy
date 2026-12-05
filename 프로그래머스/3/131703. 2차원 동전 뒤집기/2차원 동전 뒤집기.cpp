#include <string>
#include <vector>
#include <algorithm>
#include <stdio.h>

using namespace std;

int row[10];
int col[10];
int init[2] = { 0, 1 };

int solution(vector<vector<int>> beginning, vector<vector<int>> target) {
    int answer = 2147483647;
    
    for(int i : init){
        // row0이 (0 / 1) 상태일 때를 기준으로 모든 col의 0 / 1 상태 구하기
        for(int c = 0; c < beginning[0].size(); c++){
            col[c] = beginning[0][c] ^ i ^ target[0][c];
        }

        // 위에서 구한 col[0]을 기준으로 모든 row의 0 / 1 상태 구하기
        for(int r = 0; r < beginning.size(); r++){
            row[r] = beginning[r][0] ^ col[0] ^ target[r][0];
        }
        
        // 모든 칸 확인하기.
        for(int r = 0; r < beginning.size(); r++){
            for(int c = 0; c < beginning[0].size(); c++){
                if((beginning[r][c] ^ row[r] ^ col[c]) != target[r][c]){
                    answer = -1;
                    return answer;
                }
            }
        }
        
        // row, col 배열에서 1 세기
        int cnt = 0;
        for(int i = 0; i < 10; i++){
            if(col[i] == 1) cnt++;
            if(row[i] == 1) cnt++;
        }
        
        // 최솟값 찾기
        answer = min(answer, cnt);
    }
    return answer;
}