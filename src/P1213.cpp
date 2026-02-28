#include <iostream>
#include <queue>
#include <utility>
#define MAX_STATE (1u << 19)

int     min_step[MAX_STATE];
int     pre_st[MAX_STATE];// 前驱状态
int     pre_op[MAX_STATE];// 前驱操作

std::queue <std::pair<int, int>> q;// 状态，步数

inline void add1(uint32_t & value, int clk_id);
void walk();
void get_op_history(uint32_t gp_st, uint32_t start_st);

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::fill(min_step, min_step + MAX_STATE, 0x3fffffff);
    std::fill(pre_st, pre_st + MAX_STATE, -1);
    std::fill(pre_op, pre_op + MAX_STATE, 0);

    int clk_st;

    uint32_t gp_st = 0u;
    for(int i = 0;i < 9; ++ i){
        std::cin >> clk_st;
        clk_st = clk_st / 3 - 1;
        gp_st = gp_st | (clk_st << i * 2);
    }
    min_step[gp_st] = 0;
    q.push({gp_st, 0});
    walk();

    get_op_history((1u << 18) - 1, gp_st);

    return 0;
}

inline void add1(uint32_t & value, int clk_id){
    uint32_t mask = 3u << clk_id * 2;
    uint32_t clk_v = value & mask;
    value = value & ~mask;
    clk_v = clk_v + (1u << clk_id * 2) & mask;
    value = value | clk_v;
}

void walk(){
    while (!q.empty()){
        uint32_t gp_st  = q.front().first;
        int step        = q.front().second;
        q.pop();

        
        constexpr uint32_t stop_mask = (1u << 18) - 1;
        if (stop_mask == gp_st) break;

        uint32_t n_gp_st = gp_st;
        // ABDE -> 0 1 3 4
        add1(n_gp_st, 0);add1(n_gp_st, 1);add1(n_gp_st, 3);add1(n_gp_st, 4);
        if (min_step[n_gp_st] > step + 1){
            q.push({n_gp_st, step + 1});
            min_step[n_gp_st]   = step + 1;
            pre_op[n_gp_st]     = 1;
            pre_st[n_gp_st]     = gp_st;
        }

        // ABC -> 0 1 2
        n_gp_st = gp_st;
        add1(n_gp_st, 0);add1(n_gp_st, 1);add1(n_gp_st, 2);
        if (min_step[n_gp_st] > step + 1){
            q.push({n_gp_st, step + 1});
            min_step[n_gp_st]   = step + 1;
            pre_op[n_gp_st]     = 2;
            pre_st[n_gp_st]     = gp_st;
        }

        // BCEF -> 1 2 4 5
        n_gp_st = gp_st;
        add1(n_gp_st, 1);add1(n_gp_st, 2);add1(n_gp_st, 4);add1(n_gp_st, 5);
        if (min_step[n_gp_st] > step + 1){
            q.push({n_gp_st, step + 1});
            min_step[n_gp_st]   = step + 1;
            pre_op[n_gp_st]     = 3;
            pre_st[n_gp_st]     = gp_st;
        }

        // ADG -> 0 3 6
        n_gp_st = gp_st;
        add1(n_gp_st, 0);add1(n_gp_st, 3);add1(n_gp_st, 6);
        if (min_step[n_gp_st] > step + 1){
            q.push({n_gp_st, step + 1});
            min_step[n_gp_st]   = step + 1;
            pre_op[n_gp_st]     = 4;
            pre_st[n_gp_st]     = gp_st;
        }

        // BDEFH -> 1 3 4 5 7
        n_gp_st = gp_st;
        add1(n_gp_st, 1);add1(n_gp_st, 3);add1(n_gp_st, 4);add1(n_gp_st, 5);add1(n_gp_st, 7);
        if (min_step[n_gp_st] > step + 1){
            q.push({n_gp_st, step + 1});
            min_step[n_gp_st]   = step + 1;
            pre_op[n_gp_st]     = 5;
            pre_st[n_gp_st]     = gp_st;
        }

        // CFI -> 2 5 8
        n_gp_st = gp_st;
        add1(n_gp_st, 2);add1(n_gp_st, 5);add1(n_gp_st, 8);
        if (min_step[n_gp_st] > step + 1){
            q.push({n_gp_st, step + 1});
            min_step[n_gp_st]   = step + 1;
            pre_op[n_gp_st]     = 6;
            pre_st[n_gp_st]     = gp_st;
        }

        // DEGH -> 3 4 6 7
        n_gp_st = gp_st;
        add1(n_gp_st, 3);add1(n_gp_st, 4);add1(n_gp_st, 6);add1(n_gp_st, 7);
        if (min_step[n_gp_st] > step + 1){
            q.push({n_gp_st, step + 1});
            min_step[n_gp_st]   = step + 1;
            pre_op[n_gp_st]     = 7;
            pre_st[n_gp_st]     = gp_st;
        }

        // GHI -> 6 7 8
        n_gp_st = gp_st;
        add1(n_gp_st, 6);add1(n_gp_st, 7);add1(n_gp_st, 8);
        if (min_step[n_gp_st] > step + 1){
            q.push({n_gp_st, step + 1});
            min_step[n_gp_st]   = step + 1;
            pre_op[n_gp_st]     = 8;
            pre_st[n_gp_st]     = gp_st;
        }

        // EFHI -> 4 5 7 8
        n_gp_st = gp_st;
        add1(n_gp_st, 4);add1(n_gp_st, 5);add1(n_gp_st, 7);add1(n_gp_st, 8);
        if (min_step[n_gp_st] > step + 1){
            q.push({n_gp_st, step + 1});
            min_step[n_gp_st]   = step + 1;
            pre_op[n_gp_st]     = 9;
            pre_st[n_gp_st]     = gp_st;
        }

    }
}
void get_op_history(uint32_t gp_st, uint32_t start_st){
    if (gp_st == start_st) return;
    if (gp_st == -1){
        std::cout << "-1" << " ";
        return;
    }

    get_op_history(pre_st[gp_st], start_st);
    std::cout << pre_op[gp_st] << " ";
}