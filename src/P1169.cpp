#include <iostream>
#define MAXN 2010
int         n;
int         m;
bool        mapp[MAXN][MAXN];

int         head[MAXN][MAXN];
int         left[MAXN][MAXN];
int         right[MAXN][MAXN];
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::fill(&head[0][0], &head[0][0] + MAXN*MAXN, MAXN);
    std::fill(&left[0][0], &left[0][0] + MAXN*MAXN, MAXN);
    std::fill(&right[0][0], &right[0][0] + MAXN*MAXN, -1);

    std::cin >> n >> m;
    for(int i = 0;i < n; ++ i)
        for(int j = 0;j < m; ++ j)
            std::cin >> mapp[i][j];
    
    // 初始化
    for(int i = 0;i < m; ++ i)
        head[0][i] = 0;
    for(int i = 0;i < n; ++ i){
        left[i][0] = 0;
        right[i][m - 1] = m - 1;
    }

    // head的状态转移
    for(int i = 1;i < n; ++ i)
        for(int j = 0;j < m; ++ j){
            // std::cout << "x=" << i << ",y=" << j <<
            // "color="<< mapp[i][j] << std::endl;
            if(mapp[i][j] != mapp[i-1][j]) head[i][j] = head[i-1][j];
            else head[i][j] = i;
        }
    
    // left的状态转移
    for(int j = 1;j < m; ++ j)
        if(mapp[0][j] != mapp[0][j-1]) left[0][j] = left[0][j-1];
        else left[0][j] = j;
    for(int i = 1;i < n; ++ i)
        for(int j = 1;j < m; ++ j){
            int pointer = j;
            while(pointer > 0){
                if(head[i][pointer-1]<=head[i][j]
                    && mapp[i][pointer-1]!=mapp[i][pointer])
                    pointer = left[i][pointer-1];
                else
                    break;
            }
            left[i][j] = pointer;
        }
    // right的状态转移
    for(int j = m-2;j >= 0; -- j)
        if(mapp[0][j] != mapp[0][j+1]) right[0][j] = right[0][j+1];
        else right[0][j] = j;
    for(int i = 1;i < n; ++ i)
        for(int j = m-2;j >= 0; -- j){
            int pointer = j;
            while(pointer < m - 1){
                if(head[i][pointer+1]<=head[i][j]
                    && mapp[i][pointer+1]!=mapp[i][pointer])
                    pointer = right[i][pointer+1];
                else
                    break;
            }
            right[i][j] = pointer;
        }
    

    // 找正方形
    // 初始化为1，至少有一个
    int max_square  = 1;
    int max_rec     = 1;
    for(int i = 0;i < n; ++ i){
        for(int j = 0;j < m; ++ j){
            int h       = i - head[i][j] + 1;
            int l       = right[i][j] - left[i][j] + 1;
            int s_l     = std::min(h, l);
            // std::cout << i << " " << j << " " << l << " " << h << std::endl;
            max_square  = std::max(max_square, s_l * s_l);
            max_rec     = std::max(max_rec, h * l);
        }
    }
    
    std::cout << max_square << std::endl << max_rec << std::endl;
    
    
    // HEAD
    // for(int i = 0;i < n; ++ i){
    //     for(int j = 0;j < m; ++ j){
    //         std::cout << head[i][j] << " ";
    //     }
    //     std::cout << std::endl;
    // }
    
    // LEFT
    // for(int i = 0;i < n; ++ i){
    //     for(int j = 0;j < m; ++ j){
    //         std::cout << left[i][j] << " ";
    //     }
    //     std::cout << std::endl;
    // }

    // RIGHT
    // for(int i = 0;i < n; ++ i){
    //     for(int j = 0;j < m; ++ j){
    //         std::cout << right[i][j] << " ";
    //     }
    //     std::cout << std::endl;
    // }
    return 0;
}