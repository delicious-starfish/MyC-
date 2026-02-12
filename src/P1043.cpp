#include <iostream>
#include <cstring>
#define MAXN 60
#define MAXM 10
int         n;
int         m;
int         val[MAXN];
int         prefix[MAXN]; // Exclusive Prefix Sum
int         f[MAXN][MAXN][MAXM];
int         ans_max;
int         ans_min;

// Get Summation of val[l, r]
// Support Ring
int sum(int l, int r){
    if (l <= r) 
        return prefix[r + 1] - prefix[l];
    else
        return prefix[n] - prefix[l] + prefix[r + 1]; 

}

inline int bias_index(int id, int bias, int n){
    return (id + bias) % n;
}
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::fill(val, val + MAXN, -1);
    std::fill(prefix, prefix + MAXN, 0);
    ans_max = -1;
    ans_min = 100000000;

    std::cin >> n >> m;
    for(int i = 0;i < n; ++i)
        std::cin >> val[i];
    
    for(int i = 1;i <= n; ++i)
        prefix[i] = prefix[i - 1] + val[i - 1];

    for(int bias = 0; bias < n; ++ bias){
        std::fill(&f[0][0][0], &f[0][0][0] + MAXN*MAXN*MAXM, 100000000);
        for(int i = 0;i < n; ++i){
            for(int j = i; j < n; ++j)
                f[i][j][1] = (sum(bias_index(i, bias, n), bias_index(j, bias, n)) % 10 + 10) % 10;
        }

        for(int k = 2;k <= m; ++k){
            for(int i = 0;i < n; ++ i){
                for(int j = i + k - 1;j < n; ++j){
                    for(int l = i + k - 2;l < j; ++ l){
                        // std::cout << "[";
                        // for(int t1 = i; t1 <= l; ++t1)
                        //     std::cout << val[bias_index(t1, bias, n)] << ",";
                        // std::cout << "], k = " << k - 1 << ", val = " << f[i][l][k - 1] << std::endl;
                        
                        // std::cout << "[";
                        // for(int t1 = l + 1; t1 <= j; ++t1)
                        //     std::cout << val[bias_index(t1, bias, n)] << ",";
                        // std::cout << "], k = 1, val = " << f[l + 1][j][1] << std::endl;
                        
                        f[i][j][k] = std::min(f[i][j][k], f[i][l][k - 1] * f[l + 1][j][1]);
                    }
                }
            }
        }
        ans_min = std::min(ans_min, f[0][n - 1][m]);
        // std::cout << ans_min << std::endl;
        // for(int i = 0;i < n; ++i)
        //     std::cout << val[bias_index(i, bias, n)] << " ";
        // std::cout << std::endl;
        // for(int i = 0;i < n; ++i){
        //     for(int j = i;j < n; ++j)
        //         std::cout << f[i][j][1] << " ";
        //     std::cout << std::endl;
        // }
    }
    std::cout << ans_min << std::endl;

    for(int bias = 0; bias < n; ++ bias){
        std::fill(&f[0][0][0], &f[0][0][0] + MAXN*MAXN*MAXM, -1);
        for(int i = 0;i < n; ++i){
            for(int j = i; j < n; ++j)
                f[i][j][1] = (sum(bias_index(i, bias, n), bias_index(j, bias, n)) % 10 + 10) % 10;
        }

        for(int k = 2;k <= m; ++k){
            for(int i = 0;i < n; ++ i){
                for(int j = i + k - 1;j < n; ++j){
                    for(int l = i + k - 2;l < j; ++ l)
                        f[i][j][k] = std::max(f[i][j][k], f[i][l][k - 1] * f[l + 1][j][1]);
                }
            }
        }
        ans_max = std::max(ans_max, f[0][n - 1][m]);
        // std::cout << ans_max << std::endl;
        // for(int i = 0;i < n; ++i)
        //     std::cout << val[bias_index(i, bias, n)] << " ";
        // std::cout << std::endl;
    }
    std::cout << ans_max << std::endl;




    return 0;
}