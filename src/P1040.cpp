#include <iostream>
#include <cstring>
#define MAXN 40
int     max_subtree[MAXN][MAXN];
int     n;
int     value[MAXN];
// 限定子树元素构成时，本题具备最优子结构
// 得到子树的最大得分
// 中序顺序中的[l, r]
int max_sub(int l, int r){
    // 空子树 越界情况
    if (l < 0 || r < 0 || l >= n || r >= n) return 1;
    if (r - l + 1 < 1) return 1;
    // 记忆化搜索
    // 包含叶子结点
    if (max_subtree[l][r] != -1)
        return max_subtree[l][r];
    int max_score = -1;
    // 遍历尝试子树根节点
    for(int i = l; i <= r; ++ i){
        int left        = max_sub(l, i - 1);
        int right       = max_sub(i + 1, r);
        max_score       = std::max(max_score, left * right + value[i]);
    }

    max_subtree[l][r] = max_score;
    return max_score;
}
// 寻找中序遍历[l, r]中 。得分为score的子树以什么为根
void find_mid(int l, int r, int score){
    // 空子树 越界情况
    if (l < 0 || r < 0 || l >= n || r >= n) return;
    if (r - l + 1 < 1) return;
    if (l == r){
        std::cout << l + 1 << " ";
        return;
    }

    for(int i = l; i <= r; ++i){
        int left        = max_sub(l, i - 1);
        int right       = max_sub(i + 1, r);
        int score_loc   = left * right + value[i];

        if (score == score_loc){
            std::cout << i + 1 << " ";
            find_mid(l, i - 1, left);
            find_mid(i + 1, r, right);
            break;
        }
    }
}
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    std::fill(&max_subtree[0][0], &max_subtree[0][0] + MAXN * MAXN, -1);
    std::fill(value, value + MAXN, -1);

    std::cin >> n;
    for(int i = 0;i < n; ++i){
        std::cin >> value[i];
        max_subtree[i][i] = value[i];
    }
    int ans = max_sub(0, n - 1);
    std::cout << ans << std::endl;
    find_mid(0, n - 1, ans);
    std::cout << std::endl;
}