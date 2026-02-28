#include <iostream>
#include <algorithm>

struct Rec_s{
    int h;
    int w;
};

bool cmp(Rec_s a, Rec_s b){
    return a.w < b.w;
}

Rec_s       recs[4];// 矩形的形状数据
Rec_s       rSeq[4];// 矩形的排序方式
Rec_s       ans[10];// 答案
int         min_s = 0x7fffffff;
int         ans_c = 0;
bool        b_hei[101];

void update(int w, int h);  // 更新并且记录答案
void compose(); // 把矩形按序排为题目提供的6种方式。计算占地面积并更新
void dfs();
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    for(int i = 0;i < 4; ++ i)
        std::cin >> recs[i].w >> recs[i].h;
    std::fill(b_hei, b_hei + 101, false);

    dfs();

    std::sort(ans, ans + ans_c, cmp);
    std::cout << min_s << std::endl;
    for(int i = 0;i < ans_c; ++ i)
        std::cout << ans[i].w << " " << ans[i].h << std::endl;
    
    return 0;
}

void dfs(){
    // 4个矩形每个都会有颠倒情况
    // 用next_permutation来枚举4个矩形的排列
    
    // 枚举所有颠倒情况 (0~15)
    Rec_s           temp[4];
    for (int mask = 0; mask < (1 << 4); ++mask) {
        for (int i = 0; i < 4; ++i) {
            if (mask & (1 << i)) {
                temp[i].h = recs[i].w;
                temp[i].w = recs[i].h;
            } else {
                temp[i] = recs[i];
            }
        }
        
        int         indices[4] = {0, 1, 2, 3};
        do {
            for(int i = 0;i < 4; ++ i)
                rSeq[i]     = temp[indices[i]]; 
            compose();

            
        } while (std::next_permutation(indices, indices + 4));
    }
}
void compose(){
    Rec_s* r1    = &rSeq[0];
    Rec_s* r2    = &rSeq[1];
    Rec_s* r3    = &rSeq[2];
    Rec_s* r4    = &rSeq[3];

    int     w_h;
    int     h_h;
    // 第一种方案
    w_h         = r1->w + r2->w + r3->w + r4->w;
    h_h         = std::max(std::max(r1->h, r2->h), std::max(r3->h, r4->h));
    update(w_h, h_h);

    // 第二种方案
    h_h         = std::max(std::max(r1->h, r2->h), r3->h) + r4->h;
    w_h         = std::max(r1->w + r2->w + r3->w, r4->w);
    update(w_h, h_h);

    // 第三种方案
    h_h         = std::max(std::max(r1->h, r2->h) + r4->h, r3->h);
    w_h         = std::max(r1->w + r2->w, r4->w) + r3->w;
    update(w_h, h_h);

    // 第四种方案
    h_h         = std::max(r1->h, std::max(r2->h + r3->h, r4->h));
    w_h         = r1->w + std::max(r2->w, r3->w) + r4->w;
    update(w_h, h_h);

    // 第五种方案
    h_h         = std::max(r3->h, std::max(r1->h + r2->h, r4->h));
    w_h         = r3->w + std::max(r1->w, r2->w) + r4->w;
    update(w_h, h_h);

    // 第六种方案
    h_h         = std::max(r1->h + r2->h, r3->h + r4->h);
    w_h         = std::max(r1->w + r3->w, r2->w + r4->w);

}
void update(int w, int h){
    if(w * h > min_s) return;
    else if (w * h == min_s){
        if (w > h) std::swap(w, h);
        // 查重
        if(b_hei[h]) return;
        b_hei[h]     = true;
        ans[ans_c].w = w;
        ans[ans_c].h = h;
        ans_c ++;
    } else {
        ans_c = 0;
        min_s = w * h;
        std::fill(b_hei, b_hei + 101, false);
        if (w > h) std::swap(w, h);
        ans[ans_c].w = w;
        ans[ans_c].h = h;
        b_hei[h]     = true;
        ans_c ++;
    }
}