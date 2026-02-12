#include <iostream>
#include <string>
#include <cstring>
struct dictNode{
    bool    isEnd;
    int     nxtChId[26];
    int     fatherId;
};
bool is_prefix(std::string a, std::string b){
    // 检查b是否是a的前缀
    if(a.length() < b.length()) return false;
    int k;
    for(k = 0;k < b.length(); ++k)
        if(b.at(k) != a.at(k)) break;

    return (k == b.length()); 
}

int do_match(   dictNode            dictTree[],
                std::string         str, 
                int                 match_begin, 
                int                 match_end, 
                int                 boundary)
            {
    int count = 0;
    for(int i = match_begin;i < match_end; ++ i){
        int nodeId = 0;
        for(int j = i;j < boundary; ++ j){
            int transition = (int)str[j] - 'a';
            if (dictTree[nodeId].nxtChId[transition] == -1) break;
            nodeId = dictTree[nodeId].nxtChId[transition];
        }
        count += dictTree[nodeId].isEnd;
    }
    return count;
}
int main(){
    int             p;// 字符串行数
    int             k;// 目标切分数
    int             s;// 字典长度
    int             n;// 总字符串长度
    std::string     str;
    std::string     temp;
    std::string     dict[10];
    dictNode        dictTree[25];
    int             tailIds[10];
    int             tailCnt = 0;
    bool            dict_valid[10];
    int             word_count[210][210];// [i][j] 意味着从i-j (包含i, j)
    int             f[210][210];

    for(int i = 0;i < 25; ++i){
        memset(dictTree[i].nxtChId, -1, 26 * sizeof(int));
        dictTree[i].fatherId = -1;
        dictTree[i].isEnd = false;
    }
    memset(word_count, 0, sizeof(int) * 210 * 210);
    memset(f, 0, sizeof(int) * 210 * 210);

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cin >> p >> k; 
    for(int i = 0;i < p; ++ i){
        std::cin >> temp;
        str += temp;
    }
    n = str.length();
    std::cin >> s;
    for(int i = 0;i < s; ++ i){
        std::cin >> dict[i];
        dict_valid[i] = true;
    }

    // 排除冗余的单词
    for(int i = 0;i < s; ++ i){
        for(int j = 0;j < s; ++j){
            if (i == j || !dict_valid[j])
                continue;
            // 检查单词j是否是单词i的前缀
            if(is_prefix(dict[i], dict[j])){
                dict_valid[i] = false;
                break;
            }
        }
    }
    // 构建双向字典树
    int cnt = 0;
    for(int i = 0;i < s; ++ i){
        if(!dict_valid[i]) continue;
        int nodeId = 0;
        for(int j = 0;j < dict[i].length(); ++ j){
            int transition = (int)dict[i][j] - 'a';
            if (dictTree[nodeId].nxtChId[transition] == -1){
                dictTree[nodeId].nxtChId[transition] = ++cnt;
                dictTree[cnt].fatherId = nodeId;
            }
            nodeId = dictTree[nodeId].nxtChId[transition];
        }
        dictTree[nodeId].isEnd = true;
        tailIds[tailCnt++] = nodeId;
    }
    // 时间复杂度: 字典树深度为d, 原本match 一段长为x的字符串: xd
    // 时间复杂度: 在同一终点上， match长度从1 到 x 的字符串: xd

    // 总问题: 长为len的总字符串中, 长度为x的连续字符串子串有(len - x + 1)个
    // 朴素计算法 \sum_{x=1}^{len} (len-x+1)xd 大概是n^4 d
    // 更新法 \sum_{x=1}xd 大概是n^2 d
    for(int i = str.length() - 1;i >= 0; --i){
        word_count[i][i] = do_match(dictTree, str, i, i + 1, i + 1);
        for(int j = i - 1; j >= 0; --j)
            word_count[j][i] = word_count[j + 1][i] + do_match(dictTree, str, j, j + 1, i + 1);
    }

    memcpy(f, word_count, 210 * 210 * sizeof(int));
    for(int l = 2;l <= k; ++ l){
        for(int i = str.length() - 1;i >= 0; --i){
            // 这里必须倒着来
            for(int j = str.length() - 1;j >= i; -- j){
                int temp = 0;
                // 必须得切一刀，所以这里是小于号
                // 注意f[i][k]覆盖的长度至少是l - 1，不然就是虚空切割了
                for(int k = i + l - 2; k < j; ++k)
                    temp = std::max(f[i][k] + word_count[k + 1][j], temp);
                f[i][j] = temp;

                // 检测f的切分计算是否正确
                // for(int k = i;k <= j; ++ k)
                //     std::cout << str[k];
                // std::cout << ", Division = " << l << ", Match = " << temp << std::endl;
            }
        }
    }

    // 检测word_count匹配数是否正确
    // for(int i = 0;i < str.length(); ++ i){
    //     for(int j = i;j < str.length(); ++ j){
    //         for(int k = i;k <= j; ++ k)
    //             std::cout << str[k];
    //         std::cout << " " << word_count[i][j] << std::endl;
    //     }
    // }

    std::cout << f[0][str.length() - 1] << std::endl;
    
}