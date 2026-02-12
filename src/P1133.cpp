#include <iostream>
#define MAXN 100010
#define LL long long

LL          f[MAXN][3][3][3][3];// 在位置i, 1,2两棵树高度，i-1,i两棵树高度
int         v[MAXN][3]; 
int         n;

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    std::fill(&f[0][0][0][0][0], &f[0][0][0][0][0] + MAXN * 27, -1LL);
    std::fill(&v[0][0], &v[0][0] + MAXN * 3, -1);

    std::cin >> n;
    for(int i = 1;i <= n; ++ i) std::cin >> v[i][0] >> v[i][1] >> v[i][2];
    
    // 初始化起始两棵树
    for(int i = 0;i < 3; ++ i)
        for(int j = 0;j < 3; ++ j){
            // 相邻树高度相等，必然不合法
            if(i == j) continue;
            // 第一棵高度为i, 第二棵为j
            f[2][i][j][i][j] = v[1][i] + v[2][j];
        }

    // 状态转移 (i in [3, n])
    for(int i = 3;i <= n; ++ i){
        for(int s1 = 0; s1 < 3; ++ s1){
            for(int s2 = 0;s2 < 3; ++ s2){
                if (s1 == s2) continue;
                for(int h1 = 0; h1 < 3; ++ h1){
                    for(int h2 = 0;h2 < 3; ++ h2){
                        if(h1 == h2) continue;

                        // 如果是最后一棵树，要额外检查h2取值
                        if (i == n){
                            if (((h2 >= h1) ^ (h2 >= s1)) || (h2 == h1) || (h2 == s1)){
                                f[i][s1][s2][h1][h2] = -1;
                                continue;
                            }
                        }
                        
                        LL max_possible = -1LL;
                        for(int hk = 0; hk < 3; ++hk){
                            // 不符合教主对错落有致的要求
                            if (((h1 > h2) ^ (h1 > hk)) || (h1 == h2) || (h1 == hk)) continue;
                            max_possible = std::max(max_possible, f[i - 1][s1][s2][hk][h1]);
                        }
                        // 新种一棵树
                        if (max_possible == -1)
                            f[i][s1][s2][h1][h2] = -1;
                        else
                            f[i][s1][s2][h1][h2] = max_possible + v[i][h2];
                    }
                }
            }
        }
    
    }

    // 提取最大值
    LL ans = -1;
    for(int s1 = 0;s1 < 3; ++ s1)
        for(int s2 = 0;s2 < 3; ++ s2)
            for(int h1 = 0;h1 < 3; ++ h1)
                for(int h2 = 0;h2 < 3; ++ h2)
                    ans = std::max(ans, f[n][s1][s2][h1][h2]);
    
    std::cout << ans <<std::endl;

    // for(int i = 1;i <= n; ++ i){
    //     std::cout << "i  = " << i << std::endl;
    //     for(int s1 = 0;s1 < 3; ++ s1)
    //         for(int s2 = 0; s2 < 3; ++ s2)
    //             for(int h1 = 0; h1 < 3; ++ h1)
    //                 for(int h2 = 0;h2 < 3; ++ h2){
    //                     std::cout << s1 << ", " << s2 << ", " << h1 
    //                     << ", " << h2 << ": " << f[i][s1][s2][h1][h2] << std::endl;
    //                 }
    // }
    return 0;
}