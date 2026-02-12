#include <iostream>
#define MAXN 400006

int     n;
int     m;
int     k;
int     nxt[MAXN];
int     to[MAXN];
int     head[MAXN];
int     edgeCnt;
int     destroy[MAXN];
bool    exist[MAXN];
int     core[MAXN];

inline void addEdge(int f, int t);
inline void addEdgeD(int n1, int n2);
int         getCore(int node);
inline bool merge(int n1, int n2);

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::fill(nxt, nxt + MAXN, -1);
    std::fill(head, head + MAXN, -1);
    std::fill(exist, exist + MAXN, true);
    edgeCnt = 0;

    std::cin >> n >> m;
    int             x, y;
    for(int i = 0;i < m; ++ i){
        std::cin >> x >> y;
        addEdgeD(x, y);
    }

    std::cin >> k;
    for(int i = 0;i < k; ++ i){
        std::cin >> x;
        exist[x]    = false;
        destroy[i]  = x;
    }
    int     blockCnt        = n - k;
    for(int i = 0;i < n; ++ i) core[i] = i;

    for(int i = 0;i < n; ++ i){
        if (!exist[i]) continue;
        for(int j = head[i]; j != -1; j = nxt[j]){
            y   = to[j];
            if (!exist[y]) continue;

            if(merge(i, y)) blockCnt --;
        }
    }
    destroy[k]          = blockCnt;
    for(int i = k - 1;i >= 0;-- i){
        blockCnt ++;
        x                   = destroy[i];
        exist[x]   = true;
        // std::cout << "Restore Node " << destroy[i] << std::endl;
        for(int j = head[x]; j != -1; j = nxt[j]){
            y   = to[j];
            // std::cout << "Checking Node " << x << " " << y << std::endl;
            if (!exist[y]) {
                // std::cout << "Node " << y << " does not exist." << std::endl;
                continue;
            }

            if(merge(x, y)) {
                blockCnt --;
                // std::cout << "Merge node " << x << " " << y << std::endl;
            }
        }
        destroy[i]          = blockCnt;
    }

    for(int i = 0;i <= k; ++ i)
        std::cout << destroy[i] << std::endl;

    return 0;
}
inline void addEdge(int f, int t){
    to[edgeCnt]     = t;
    nxt[edgeCnt]    = head[f];
    head[f]         = edgeCnt;
    edgeCnt         += 1;
}
inline void addEdgeD(int n1, int n2){
    addEdge(n1, n2);
    addEdge(n2, n1);
}
int getCore(int node){
    if (core[node] == node) return node;
    int new_core    = getCore(core[node]);

    core[node]      = new_core;
    return new_core;
}
inline bool merge(int n1, int n2){
    int c1      = getCore(n1);
    int c2      = getCore(n2);
    if (c1 == c2) return false;
    core[c2]    = c1;

    return true;
}