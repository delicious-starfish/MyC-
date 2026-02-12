#include <iostream>
#define MAXN 55
#define BIG 0x7fffffff
inline void dst(int& x, int& y, int dir ,int step){
    // std::cout << dir << std::endl;
    switch(dir){
        case 0:// 东
        y = y + step;
        break;
        case 1:// 南
        x = x + step;
        break;
        case 2:// 西
        y = y - step;
        break;
        case 3:// 北
        x = x - step;
        break;
        default:
        std::cout << "非法方向" << std::endl;
    }
}
int         f[MAXN][MAXN][4];   // 机器人从起点来到(i,j) 方向为k时的最少秒数
bool        valid[MAXN][MAXN];  // 点(i, j)是否可以站立
void walk(int x, int y, int dir, int step, int end_x, int end_y, int m, int n){
    // 终止条件
    if (step >= f[x][y][dir]) return;
    // 先记录，再考虑终点退出情况
    f[x][y][dir] = step;
    if (x == end_x && y == end_y) return;

    // 转移操作

    // 旋转操作
    walk(x, y, ((dir + 1) % 4 + 4) % 4, step + 1, end_x, end_y, m, n);
    walk(x, y, ((dir - 1) % 4 + 4) % 4, step + 1, end_x, end_y, m, n);

    // 步进操作
    int dst_x = x;
    int dst_y = y;
    dst(dst_x, dst_y, dir, 1);
    if(dst_x < 0 || dst_x >= m || dst_y < 0 || dst_y >= n) return;
    if(!valid[dst_x][dst_y]) return;
    walk(dst_x, dst_y, dir, step + 1, end_x, end_y, m, n);

    dst_x = x;
    dst_y = y;
    dst(dst_x, dst_y, dir, 2);
    if(dst_x < 0 || dst_x >= m || dst_y < 0 || dst_y >= n) return;
    if(!valid[dst_x][dst_y]) return;
    walk(dst_x, dst_y, dir, step + 1, end_x, end_y, m, n);

    dst_x = x;
    dst_y = y;
    dst(dst_x, dst_y, dir, 3);
    if(dst_x < 0 || dst_x >= m || dst_y < 0 || dst_y >= n) return;
    if(!valid[dst_x][dst_y]) return;
    walk(dst_x, dst_y, dir, step + 1, end_x, end_y, m, n);


    
    
}


int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    // 方向: 东南西北
    int     m;
    int     n;
    int     start_x;
    int     start_y;
    int     start_dir;
    int     end_x;
    int     end_y;

    std::fill(&valid[0][0], &valid[0][0] + MAXN*MAXN, true);
    std::fill(&f[0][0][0], &f[0][0][0] + MAXN*MAXN*4, BIG);

    for(int i = 0;i < MAXN; ++ i){
        valid[i][0] = false;
        valid[0][i] = false;
    }


    std::cin >> m >> n;
    int     temp;
    for(int i = 0;i < m;++ i)
        for(int j = 0;j < n; ++ j){
            std::cin >> temp;
            if (temp == 1){
                valid[i][j]         = false;
                valid[i + 1][j]     = false;
                valid[i + 1][j + 1] = false;
                valid[i][j + 1]     = false;
            }
        }
    
    char dir;
    std::cin >> start_x >> start_y >> end_x >> end_y >> dir;
    if (dir == 'E')     start_dir = 0;
    else if(dir == 'S') start_dir = 1;
    else if(dir == 'W') start_dir = 2;
    else if(dir == 'N') start_dir = 3;

    // f[start_x][start_y][start_dir] = 0;
    walk(start_x, start_y, start_dir, 0, end_x, end_y, m, n);

    int ans = std::min(
        std::min(f[end_x][end_y][0],f[end_x][end_y][1]),
        std::min(f[end_x][end_y][2],f[end_x][end_y][3])
    );
    if(ans == BIG)  std::cout << "-1" << std::endl;
    else            std::cout << ans << std::endl;


    // Debug INFO
    // std::cout << "Valid Map:" << std::endl; 
    // for(int i = 0;i < m; ++ i){
    //     for(int j = 0;j < n; ++ j)
    //         std::cout << valid[i][j] << " ";
    //     std::cout << std::endl;
    // }
    // std::cout << "Time Cost Map:" << std::endl;
    // for(int i = 0;i < m; ++ i){
    //     for(int j = 0;j < n; ++ j){
    //     int temp = std::min(
    //     std::min(f[i][j][0],f[i][j][1]),
    //     std::min(f[i][j][2],f[i][j][3]));
    //         std::cout << (temp == BIG ? -1 : temp) << " ";
    //     }
    //     std::cout << std::endl;
    // }
    return 0;
}