#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
#include <iostream>

using namespace std;

vector<string> substring(string str){
    // 대문자 통일
    for (char& c : str) c = toupper(c);
    
    vector<string> setstr;
    for(int i = 0; i < str.size() - 1; i++){
        char c1 = str[i];
        char c2 = str[i + 1];
        
        // 알파벳이 아닌경우 제외하기
        if(!isalpha(c1) || !isalpha(c2)) continue;
        
        setstr.push_back({c1, c2});
    }
    
    sort(setstr.begin(), setstr.end());
    return setstr;
}

int solution(string str1, string str2) {
    int answer = 0;
    
    vector<string> str1v = substring(str1);
    vector<string> str2v = substring(str2);
    
    if (str1v.size() == 0 && str2v.size() == 0) {
        return 1 * 65536;
    }
    
    
    // 두 개의 문자열 집합에서 중복되는 원소 고르기 = 교집합
    vector<string> inter;
    set_intersection(str1v.begin(), str1v.end(), str2v.begin(), str2v.end(), back_inserter(inter));
    
    int i = inter.size();
    int u = (str1v.size() + str2v.size() - i) != 0 ? 
        str1v.size() + str2v.size() - i : 1;
    
    answer = (i * 65536 / u);
    
    return answer;
}