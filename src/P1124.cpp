#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

#define MAXN 10010

std::string s;
std::string l;
int search(std::string str, char target, bool book[]){
    int l   = 0;
    int r   = str.size() - 1;
    int ans = -1;
    int value = target - 'a';
    while(l <= r){
        int mid = (l + r) / 2;
        int cur = str[mid] - 'a';
        if (cur == value && !book[mid]){ 
            ans = mid;
            l = mid + 1;
        }
        else if (cur == value && book[mid])
            r = mid - 1;

        if (cur > value)
            r = mid - 1;
        else if(cur < value)
            l = mid + 1;
    }
    if (str[r] == target && !book[r])
        return r;
    return ans;
}
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, p;
    bool book[MAXN];
    std::fill(book, book + MAXN, false);
    std::cin >> n;
    std::cin >> s;
    std::cin >> p;
    // std::cout << s << std::endl;
    l = s;
    // s 是头部字符串
    std::sort(s.begin(), s.end());
    std::vector <char> ans_reverse;
    ans_reverse.reserve(MAXN);

    char first = l[p - 1];
    int pointer = -1;
    for(int i = 0;i < s.size(); ++i)
        if(s[i] == first){
            pointer = i;
            break;
        } 
    // 不能把这个标记删除，因为从算法上看不可能会搜到这个开头。而一旦删除会出现严重的假设失败

    for(int i = 0;i < n - 1; ++ i){
        char nxt_last = l[pointer];
        // std::cout << pointer << std::endl;
        ans_reverse.push_back(nxt_last);

        pointer = search(s, nxt_last, book);
        book[pointer] = true;
    }

    ans_reverse.push_back(first);
    for(int i = ans_reverse.size() - 1; i >= 0; -- i)
        std::cout << ans_reverse[i];
    std::cout << std::endl;



    return 0;
}