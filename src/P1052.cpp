#include <iostream>
#include <cstring>
#include <algorithm>
#define MAXM 110
#define MAXT 15
#define BIG 0x7f7f7f
int     l;                          // 独木桥长度
int     s;                          // 跳跃最短距离
int     t;                          // 跳跃最长距离
int     m;                          // 石子个数
int     f[MAXM * MAXT * MAXT];      // 跳到压缩后位置i时，最少经过f[i]个石子
int     stonePos[MAXM];             // 压缩前各个石头的位置
bool    isStone[MAXM * MAXT * MAXT];// 压缩后位置i是否是石子
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> l;
    std::cin >> s >> t >> m;
    for(int i = 0;i < m; ++ i)
        std::cin >> stonePos[i];
    std::sort(stonePos, stonePos + m);

    std::fill(f, f + MAXM*MAXT*MAXT, BIG);
    std::fill(isStone, isStone + MAXM*MAXT*MAXT, false);

    if (s != t){
        int prePos          = 0;            // 之前的石子压缩后位置，初始化为起点
        const int threshold = s * (s + 1);  // 大于这个距离则会被规范为这个距离
        int end;
        f[0]                = 0;
        // 构建新的Bridge，更具体一点，即进行状态压缩
        for(int i = 0;i < m; ++ i){
            int diff = -1;
            if (i == 0) diff = stonePos[0];
            else        diff = stonePos[i] - stonePos[i - 1];

            diff = std::min(threshold, diff);
            isStone[prePos + diff] = true;
            prePos += diff;
        }

        // 确认终点位置, 压缩前终点坐标就是l
        int diff    = std::min(threshold, l - stonePos[m - 1]);
        end         = prePos + diff;
        // 状态转移
        for(int i = 1;i < end + t; ++i){
            int min = BIG;
            for(int k = std::max(0, i - t); k < std::max(0, i - s + 1); ++k){
                min = std::min(min, f[k]);
            }
            if (min == BIG) f[i] = BIG;
            else f[i] = min + isStone[i];
        }
        // 提取最优解
        int ans = BIG;
        for(int i = end;i < end + t; ++i)
            ans = std::min(ans, f[i]);
        std::cout << ans << std::endl;

        // 检查状态转移数组
        // for(int i = 0;i < end + t; ++i)
        //     std::cout << f[i] << " ";
        // std::cout << std::endl;
    } else {
        // 特判，此时只有一条可达路线
        int ans = 0;
        for(int i = 0;i < m; ++ i)
            ans += (stonePos[i] % s == 0);
        
        std::cout << ans << std::endl;
    }

    
    

    return 0;
}