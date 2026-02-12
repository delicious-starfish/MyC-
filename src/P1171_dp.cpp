#include <iostream>
#include <stack>
#define MAXN 25
#define MAXS (1<<21)


int         n;
int         mapp[MAXN][MAXN];
int         f[MAXN][MAXS];

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::fill(&f[0][0], &f[0][0] + MAXN*MAXS, 0x7f7f7f7f);

    std::cin >> n;
    for(int i = 0;i < n; ++ i){
        for(int j = 0;j < n; ++ j)
            std::cin >> mapp[i][j];
    }

    f[0][1] = 0;
    for(int i = 1;i <= (1<<n)-1; ++ i){
        for(int pos = 0;pos < n; ++ pos){
            if((i & (1<<pos)) == 0) continue;
            int dep_status = i ^ (1<<pos);
            for(int dep = 0; dep < n; ++ dep){
                if((dep_status & (1<<dep)) == 0) continue;
                f[pos][i] = std::min(f[pos][i], f[dep][dep_status] + mapp[dep][pos]);
            }
        }
    }

    int ans = 0x7fffffff;
    for(int i = 0;i < n; ++ i)
        ans = std::min(ans, f[i][(1<<n)-1] + mapp[i][0]);
    std::cout << ans << std::endl;

    return 0;
}