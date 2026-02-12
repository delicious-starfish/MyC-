#include <iostream>
#include <cstring>
#define MAXN 60
int             f[MAXN][MAXN][MAXN][MAXN];
int             mapp[MAXN][MAXN];
int max_4(int a, int b, int c, int d){
    return std::max(std::max(a, b), std::max(c, d));
}
int main(){
    int         m           =   0;
    int         n           =   0;

    memset(f    , 0, MAXN * MAXN * MAXN * MAXN * sizeof(int));
    memset(mapp , 0, MAXN * MAXN * sizeof(int));

    std::cin >> m >> n;
    for(int i = 1;i <= m; ++ i)
        for(int j = 1;j <= n; ++ j)
            std::cin >> mapp[i][j];
    
    for(int x_1 = 1;x_1 <= m; ++ x_1)
        //避免使用变量名如y1
        for(int y_1 = 1; y_1 <= n; ++ y_1)
            for(int x_2 = 1;x_2 <= m; ++ x_2)
                for(int y_2 = 1;y_2 <= n; ++ y_2){
                    if(x_1 == x_2 && y_1 == y_2)
                        continue;
                    f[x_1][y_1][x_2][y_2] = max_4(
                      f[x_1 - 1][y_1][x_2 - 1][y_2], 
                      f[x_1 - 1][y_1][x_2][y_2 - 1],
                      f[x_1][y_1 - 1][x_2 - 1][y_2],
                      f[x_1][y_1 - 1][x_2][y_2 - 1]
                    ) + mapp[x_1][y_1] + mapp[x_2][y_2];
                }
    
    int         ans         =   std::max(
        f[m - 1][n][m][n - 1],
        f[m][n - 1][m - 1][n]
    ) + mapp[m][n];

    std::cout << ans << std::endl;

    return 0;
}