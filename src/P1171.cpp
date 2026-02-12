#include <iostream>
#include <queue>
#include <bitset>
#define MAXN 25
#define MAXS (1<<21)
struct bfs_state{
    int vis_state;
    int current_pos;
};
int         mapp[MAXN][MAXN];
int         f[MAXN][MAXS];
int         n;


void        bfs(int start_pos){
    std::queue<bfs_state>   state_to_visit;
    int                     cur_state_v     = 0 | (1 << start_pos); 
    f[start_pos][cur_state_v]               = 0;
    for(int i = 0;i < n; ++ i){
        if(i == start_pos) continue;
        // 是否访问过
        if((cur_state_v & (1<<i)) > 0) continue;
        int nxt_state_v = cur_state_v | (1 << i);
        f[i][nxt_state_v] = f[start_pos][cur_state_v] + mapp[start_pos][i];
        bfs_state nxt_state{nxt_state_v, i};
        state_to_visit.push(nxt_state);
    }

    while(!state_to_visit.empty()){
        bfs_state   cur_state   = state_to_visit.front();
        int         cur_state_v = cur_state.vis_state;
        int         cur_pos     = cur_state.current_pos;
        // std::cout << "Arrive at " << cur_pos << " with status = " << std::bitset<10>(cur_state_v) << std::endl;
        state_to_visit.pop();

        for(int i = 0;i < n; ++ i){
            if (i == cur_pos) continue;
            if((cur_state_v & (1<<i)) > 0) continue;
            int nxt_state_v     = cur_state_v | (1 << i);
            int nxt_cost        = f[cur_pos][cur_state_v] + mapp[cur_pos][i];
            if(nxt_cost >= f[i][nxt_state_v] && f[i][nxt_state_v] != -1) continue;

            f[i][nxt_state_v]   = nxt_cost;
            bfs_state nxt_state{nxt_state_v, i};
            state_to_visit.push(nxt_state);
        }
    }
}

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::fill(&mapp[0][0], &mapp[0][0] + MAXN*MAXN, -1);
    std::fill(&f[0][0], &f[0][0] + MAXN*MAXS, -1);

    std::cin >> n;

    for(int i = 0;i < n; ++ i)
        for(int j = 0;j < n; ++ j)
            std::cin >> mapp[i][j];
    bfs(0);

    int     ans = -1;
    for(int i = 1;i < n; ++ i)
        if(ans != -1) ans = std::min(ans, f[i][(1<<n)-1]+mapp[i][0]);
        else ans = f[i][(1<<n)-1]+mapp[i][0];
    // std::cout << f[0][(1<<n) - 1] << std::endl;
    std::cout << ans << std::endl;
    return 0;
}