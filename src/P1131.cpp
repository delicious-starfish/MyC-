#include <iostream>
#define MAXN 500010
#define BIG 0x7fffffff
#define LL long long
int         head[MAXN];
int         nxt[MAXN * 2];
int         dst[MAXN * 2];
int         len[MAXN * 2];
LL          f[MAXN];
LL          depth[MAXN];
int         n;
int         s;

void minOperation(int pos, int father){
    bool isLeaf = true;
    // 递归，先算下面的子树
    for(int i = head[pos];i != -1; i = nxt[i]){
        int neighbour = dst[i];
        if(neighbour != father){
            isLeaf = false;
            minOperation(neighbour, pos);
        }
    }
    if (isLeaf){
        depth[pos] = 0;
        f[pos] = 0;
        return;
    }
    LL opCount = 0;
    LL maxDim = -1;
    for(int i = head[pos];i != -1;i = nxt[i]){
        int neighbour = dst[i];
        if(neighbour == father) continue;
        LL latency = len[i];
        maxDim = std::max(maxDim, latency + depth[neighbour]);
        opCount += f[neighbour];
    }
    depth[pos] = maxDim;
    for(int i = head[pos];i != -1;i = nxt[i]){
        int neighbour = dst[i];
        if(neighbour == father) continue;
        LL latency = len[i];
        opCount += (maxDim - latency - depth[neighbour]);
    }
    f[pos] = opCount;
}
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::fill(dst, dst + MAXN * 2, -1);
    std::fill(nxt, nxt + MAXN * 2, -1);
    std::fill(head, head + MAXN, -1);
    std::fill(f, f + MAXN, BIG);
    std::fill(depth, depth + MAXN, 0);

    std::cin >> n;
    std::cin >> s;
    for(int i = 0;i < n - 1; ++ i){
        int a, b, t;
        std::cin >> a >> b >> t;
        nxt[i * 2] = head[a];
        nxt[i * 2 + 1] = head[b];
        len[i * 2] = t;
        len[i * 2 + 1] = t;
        dst[i * 2] = b;
        dst[i * 2 + 1] = a;
        head[a] = i * 2;
        head[b] = i * 2 + 1;
    }

    // 以S为根进行树上DP
    minOperation(s, -1);
    std::cout << f[s] << std::endl;
    return 0;
}