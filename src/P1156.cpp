#include <iostream>
#include <algorithm>
#define MAXG 110
#define MAXT 6010

struct garbage{
    int drop_time;
    int height;
    int alive_time;
};
bool cmp(garbage a, garbage b){
    if (a.drop_time != b.drop_time)
        return a.drop_time < b.drop_time;
    else
        return a.alive_time > b.alive_time;
}

int         f[MAXG][MAXT];
int         d;
int         g;
garbage     garb[MAXG];
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::fill(&f[0][0], &f[0][0] + MAXG*MAXT, -1);

    std::cin >> d >> g;
    for(int i = 1;i <= g; ++ i)
        std::cin >> garb[i].drop_time >> garb[i].alive_time >> garb[i].height;
    
    std::sort(garb + 1, garb + g + 1, cmp);
    int maxx = -1;
    int ans = -1;
    f[0][10] = 0;
    garb[0].alive_time = 0;
    garb[0].drop_time = 0;
    garb[0].height = 0;

    for(int i = 1;i <= g; ++ i){
        for(int t = 0;t < MAXT; ++t){
            int time_elasped = garb[i].drop_time - garb[i-1].drop_time;
            if(t+time_elasped < MAXT && f[i-1][t+time_elasped] >= 0) 
                f[i][t] = std::max(f[i][t], f[i-1][t+time_elasped] + garb[i].height);
            if(t-garb[i].alive_time+time_elasped < MAXT && t-garb[i].alive_time+time_elasped >= time_elasped && f[i-1][t-garb[i].alive_time+time_elasped] >= 0) 
                f[i][t] = std::max(f[i][t], f[i-1][t-garb[i].alive_time+time_elasped]);

            maxx = std::max(maxx, f[i][t]);
        }
        if(maxx >= d){
            // std::cout << maxx << " " << d << " " << i << std::endl;
            ans = i;
            break;
        }
    }
    if (ans != -1) std::cout << garb[ans].drop_time << std::endl;
    else{
        // std::cout << "DEAD" << std::endl;
        // 计算维生时间
        int energy_cnt  = 10;
        int alive_cnt   = 0;
        int i = 1;
        for(i = 1;i <= g; ++ i){
            int time_elasped = garb[i].drop_time - garb[i-1].drop_time;
            if(energy_cnt >= time_elasped){
                alive_cnt += time_elasped;
                energy_cnt -= time_elasped;
            } else {
                // 嗝屁了
                alive_cnt += energy_cnt;
                break;
            }
            energy_cnt += garb[i].alive_time;
        }
        if(i > g) alive_cnt += energy_cnt;
        // std::cout << i << " " << g << std::endl;
        std::cout << alive_cnt << std::endl;
    }
    

    // for(int i = 1;i <= g; ++i){
    //     for(int t = 0; t <= 3; ++ t){
    //         std::cout << i << " " << t << " " << f[i][t] << std::endl;
    //     }
    //     std::cout << "-------------------" << std::endl;
    // }
    return 0;
}