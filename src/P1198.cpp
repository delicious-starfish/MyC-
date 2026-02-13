#include <iostream>
#include <iomanip>
#define MAXN 200005
struct Num{
    int ts;
    int v;
};
Num     lis[MAXN];
int     lis_cnt = -1;
int     m;
int     d;

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> m >> d;
    int     t = 0;
    int     ts_cur = 0;
    char    type;
    int     p;
    for(int i = 0;i < m; ++ i){
        std::cin >> type >> p;
        if (type == 'A'){
            Num new_num{++ts_cur, (t+p) % d};
            while(lis_cnt >= 0 && lis[lis_cnt].v <= new_num.v)
                lis_cnt --;
            lis[++lis_cnt] = new_num;
            // std::cout << "-----------------------------------" << std::endl;
            // for(int k = 0;k <= lis_cnt; ++ k)
            //     std::cout << std::setw(3) << lis[k].ts;
            // std::cout << std::endl;
            // for(int k = 0;k <= lis_cnt; ++ k)
            //     std::cout << std::setw(3) << lis[k].v;
            // std::cout << std::endl << "-----------------------------------" << std::endl;
        } else if (type == 'Q'){
            int l       = 0;
            int r       = lis_cnt;
            int ts_tg   = ts_cur - p + 1;
            // std::cout << "Current time stamp = " << ts_cur << std::endl;
            // std::cout << std::setw(21) <<  "Target time stamp = " << ts_tg << std::endl;
            while(l < r){
                int mid = (l + r) / 2;
                if (lis[mid].ts < ts_tg) l = mid + 1;
                else if (lis[mid].ts == ts_tg){
                    r = mid;
                    break;
                } else if (lis[mid].ts > ts_tg){
                    r = mid;
                }
            }
            std::cout << lis[r].v << std::endl;
            t = lis[r].v;
        }
    }
    return 0;
}