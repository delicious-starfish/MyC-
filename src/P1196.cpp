#include <iostream>
#define MAXN 30100
#define MAXN_T 30000

int hd[MAXN];       // 战舰i所在的队列之头，如果自己是头，那么为自己
int seq[MAXN];      // 战舰i在其队列的第seq[i]位
int cap[MAXN];      // 战舰i如果为头，那么队列的长度为cap[i]
int T;

int get_head(int id){
    if (hd[id] == id) return id;
    int od_hd       = hd[id];

    int nw_hd       = get_head(od_hd);
    seq[id]         += seq[od_hd];
    hd[id]          = nw_hd;
    return nw_hd;
    
}
void merge(int front, int end){
    int ft_hd       = get_head(front);
    int ed_hd       = get_head(end);

    if (ft_hd != ed_hd){
        hd[ed_hd] = ft_hd;
        seq[ed_hd] += cap[ft_hd];
        cap[ft_hd] += cap[ed_hd];
        cap[ed_hd] = 0;

    }
    
}
inline int abs(int num){
    return (num > 0) ? num : num * -1;
}
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> T;
    std::fill(seq, seq + MAXN, 0);
    std::fill(cap, cap + MAXN, 1);

    for(int i = 1;i <= MAXN_T; ++ i) hd[i] = i;

    char    type;
    int     i;
    int     j;

    for(int k = 0;k < T; ++ k){
        std::cin >> type >> i >> j;
        if (type == 'M') merge(j, i);
        else if (type == 'C'){
            int hd_i    = get_head(i);
            int hd_j    = get_head(j);

            // std::cout << "Head: " << hd_i << " " << hd_j << std::endl;
            if(hd_i != hd_j) std::cout << "-1" << std::endl;
            else{
                std::cout << abs(seq[i] - seq[j]) - 1 << std::endl;
                // std::cout << "Seq: " << seq[i] << " " << seq[j] << std::endl;
            }
        }
    }

    return 0;
}