# include <iostream>
# define MAXN 2048

bool    exist[MAXN];    // 节点是否被删除
int     layer[MAXN];    // 节点所在的层级
bool    is_left[MAXN];  // 该节点是否为左子，根节点恒为true
int     p[MAXN];        // 对于节点i而言，它在显示时前面应当有p[i]个空格
int     nxt_Id[MAXN];   // 下一行有效节点的编号
int     max_ly;         // 树的最大层级
int     m;              // 删除的节点数量
int     nxt_c;          // 下一行有几个有效节点
int     max_node = 0;   // 总节点数

inline int  lcId(int node_id);// left child id
inline int  rcId(int node_id);// right child id
inline int  fId(int node_id); // father id
inline bool isleaf(int node_id);
int         get_Cb(int node_id);
int         get_p(int node_id);

void remove(int node_id){
    if(node_id == -1 || node_id >= max_node || !exist[node_id]) return;
    exist[node_id] = false;

    if (!isleaf(node_id)){
        int lc = lcId(node_id);
        int rc = rcId(node_id);

        remove(lc);
        remove(rc);
    }
}
int main(){
    std::cin >> max_ly >> m;
    std::fill(exist, exist + MAXN, true);
    std::fill(p, p + MAXN, -1);
    std::fill(nxt_Id, nxt_Id + MAXN, -1);


    int cur_layer       = 1;
    int cur_layer_cap   = (1 << cur_layer) - 1;
    max_node        = (1 << max_ly) - 1;
    
    for(int i = 0;i < max_node; ++ i){
        if (i + 1 > cur_layer_cap){
            cur_layer ++;
            cur_layer_cap = (1 << cur_layer) - 1;
        }
        layer[i] = cur_layer;
    }
    
    for(int i = 0;i < max_node; ++ i){
        int f = fId(i);
        if (f == -1)            is_left[i] = true;
        else if (i == lcId(f))  is_left[i] = true;
        else                    is_left[i] = false;
    }

    for(int i = 0;i < m; ++ i){
        int rm_ly, rm_ly_id;
        std::cin >> rm_ly >> rm_ly_id;
        int rm_id = (1 << rm_ly - 1) - 1 + rm_ly_id - 1;// 1 1 -> 0
        remove(rm_id);
    }
    
    for(int i = 0;i < max_node; ++ i) get_p(i);

    nxt_c       = 1;
    nxt_Id[0]   = 0;
    int d_ly    = 0;// 距离下一行有几层

    if (!exist[0]) nxt_c = 0;
    while(nxt_c > 0){
        // for(int i = 0;i < nxt_c; ++ i){
        //     std::cout << nxt_Id[i] << " ";
        // }
        // std::cout << d_ly << " " << std::endl;
        if(d_ly != 0){
            int pointer = 0;
            int cnt     = 0;
            int nxt_slash = -1;
            if (is_left[nxt_Id[0]]) nxt_slash = p[nxt_Id[0]] + d_ly;
            else                    nxt_slash = p[nxt_Id[0]] - d_ly;
            while(pointer < nxt_c){
                if(cnt < nxt_slash) std::cout << " ";
                else{
                    if (is_left[nxt_Id[pointer]])   std::cout <<"/";
                    else                            std::cout << "\\";
                       
                    if (pointer + 1 < nxt_c && is_left[nxt_Id[pointer + 1]])    nxt_slash = p[nxt_Id[pointer + 1]] + d_ly;
                    else if (pointer + 1 < nxt_c)                               nxt_slash = p[nxt_Id[pointer + 1]] - d_ly;
                    pointer ++;
                }
                cnt ++;
            }
        } else if (d_ly == 0){
            int pointer     = 0;
            int cnt         = 0;
            int nxt_node_p  = p[nxt_Id[0]];
            while(pointer < nxt_c){
                if(cnt < nxt_node_p) std::cout << " ";
                else{
                    std::cout << "o";
                    if (pointer + 1 < nxt_c) nxt_node_p = p[nxt_Id[pointer + 1]];
                    pointer ++;
                }
                cnt ++;
            }

            // 重置nxt_Id
            int nxt_c_new = 0;
            int nxt_Id_new[MAXN];
            for(int i = 0;i < nxt_c; ++ i){
                int l   = lcId(nxt_Id[i]);
                int r   = rcId(nxt_Id[i]);

                if(l != -1 && exist[l]) nxt_Id_new[nxt_c_new++] = l;
                if(r != -1 && exist[r]) nxt_Id_new[nxt_c_new++] = r;
            }
            if (nxt_c_new > 0){
                d_ly = get_Cb(nxt_Id[0]) - get_Cb(lcId(nxt_Id[0]));
                std::copy(nxt_Id_new, nxt_Id_new + nxt_c_new, nxt_Id);
            }
            nxt_c = nxt_c_new;
        }

        std::cout << std::endl;
        d_ly --;
    }

    // for(int i = 0;i < max_node; ++ i) std::cout << layer[i] << " ";
    // std::cout << std::endl;
    // for(int i = 0;i < max_node; ++ i) std::cout << p[i] << " ";
    // std::cout << std::endl; 

    return 0;
}

inline int lcId(int node_id){
    int child_id = node_id * 2 + 1;
    if(child_id >= max_node)
        return -1;
    return child_id;
}
inline int rcId(int node_id){
    int child_id = node_id * 2 + 2;
    if(child_id >= max_node)
        return -1;
    return child_id;
}
inline bool isleaf(int node_id){
    int left_child_id = lcId(node_id);
    int right_child_id = rcId(node_id);

    bool lc_nexist = (left_child_id >= max_node) || !exist[left_child_id];
    bool rc_nexist = (right_child_id >= max_node) || !exist[right_child_id];

    return lc_nexist && rc_nexist;
}
inline int fId(int node_id){
    if(node_id == 0) return -1;
    return (node_id - 1) / 2;
}
int get_Cb(int node_id){
    int li      = layer[node_id];
    int Cb_i    = -1;
    if(li == max_ly)            Cb_i = 0;
    else if(li == max_ly - 1)   Cb_i = 2;
    else if(li < max_ly - 1)    Cb_i = 6 * (1 << max_ly - li - 2) - 1;
    else                        std::cout << "节点层数超出树的层数" <<  std::endl;

    return Cb_i;
}

int get_p(int node_id){
    if (p[node_id] > 0) return p[node_id];

    // 求Cb_i
    int Cb_i    = get_Cb(node_id);
    
    // 求Lb_i
    int f       = fId(node_id);
    int Lb_i    = -1;
    if(f == -1){
        // 根节点
        p[node_id]  = Cb_i;
        return Cb_i;
    }
    if(p[f] == -1) get_p(f);

    if(layer[node_id] == max_ly) Cb_i = 1;

    if(node_id == lcId(f))      Lb_i = p[f] - Cb_i - 1;
    else if(node_id == rcId(f)) Lb_i = p[f] + Cb_i + 1;
    else                        std::cout << "父子求解算法有误" << std::endl;

    p[node_id]  = Lb_i;
    return Lb_i;
}