#include <string>
#include <vector>
#include <algorithm>
#include <stdio.h>

using namespace std;

int dx[4] = { -1, 1, 0, 0 };
int dy[4] = { 0, 0, -1, 1 };
vector<string> game;
int M, N;


// 직선 탐색 
bool straightline(int x1, int y1, int x2, int y2, char target){
    for(int x = min(x1, x2); x <= max(x1, x2); x++){
        for(int y = min(y1, y2); y <= max(y1, y2); y++){
            if(game[x][y] != '.' && game[x][y] != target) return false;
        }
    }
    return true;
}

// 전역 변수를 정의할 경우 함수 내에 초기화 코드를 꼭 작성해주세요.
string solution(int m, int n, vector<string> board) {
    string answer = "";
    game = board; M = m; N = n;
    vector<pair<int,int>> pos[26];

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (board[i][j] != '.' && board[i][j] != '*')
                pos[board[i][j] - 'A'].push_back({i, j});
    
    for (int k = 0; k < 26;) {
        if (pos[k].empty()) {
            k++;
            continue;
        }
        
        auto [x1, y1] = pos[k][0];
        auto [x2, y2] = pos[k][1];
        char target = 'A' + k;
        
        // 두 점이 직선상의 위치인 경우
        if(x1 == x2 || y1 == y2){
            if(straightline(x1, y1, x2, y2, target)){
                game[x1][y1] = '.'; game[x2][y2] = '.';
                pos[k].clear();
                
                answer += target;
                k = 0; continue;
            }
        }
        else {
            bool way1 = straightline(x1, y1, x2, y1, target)  
                &&  straightline(x2, y1, x2, y2, target);
            bool way2 = straightline(x1, y1, x1, y2, target)  
                &&  straightline(x1, y2, x2, y2, target);
            
            if(way1 || way2){
                game[x1][y1] = '.'; game[x2][y2] = '.';
                pos[k].clear();

                answer += target;
                k = 0; continue;
            }
        }
        k++;
    }
    for(int i = 0; i < 26; i++)
        if(!pos[i].empty()) answer = "IMPOSSIBLE";
    
    return answer;
}