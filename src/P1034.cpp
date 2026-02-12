#include <iostream>
#include <cstring>
struct Rec{
    int x1, x2;
    int y1, y2;
    int s;
};
inline bool inside(const Rec& rec, int x, int y){
    bool xIn = (x >= rec.x1) && (x <= rec.x2);
    bool yIn = (y >= rec.y1) && (y <= rec.y2);

    return xIn && yIn;
}
void expand(Rec& rec, int x, int y){
    if (rec.x1 == -1 && rec.x2 == -1 && rec.y1 == -1 && rec.y2 == -1){
        rec.x1 = x;
        rec.x2 = x;
        rec.y1 = y;
        rec.y2 = y;
        rec.s = 0;
        return;
    }
    if (inside(rec, x, y))
        return;
    // 加点
    if (rec.x1 > x) rec.x1 = x;
    else if (rec.x2 < x) rec.x2 = x;

    if (rec.y1 > y) rec.y1 = y;
    else if(rec.y2 < y) rec.y2 = y;

    rec.s = (rec.x2 - rec.x1) * (rec.y2 - rec.y1);
}
inline bool hasConflict_region(int a1, int b1, int a2, int b2){
    return ! (b1 < a2 || b2 < a1); 
}
bool hasConflict(const Rec& rec1, const Rec& rec2){
    if (rec1.x1 == -1 && rec1.x2 == -1 && rec1.y1 == -1 && rec1.y2 == -1)
        return false;
    if (rec2.x1 == -1 && rec2.x2 == -1 && rec2.y1 == -1 && rec2.y2 == -1)
        return false;

    bool xConflict = hasConflict_region(rec1.x1, rec1.x2, rec2.x1, rec2.x2);
    bool yConflict = hasConflict_region(rec1.y1, rec1.y2, rec2.y1, rec2.y2);
    return xConflict && yConflict;
}
void show_rec(const Rec& rec){
    std::cout << "(" << rec.x1 << ", " << rec.x2 << ")(" << rec.y1 << ", "
            << rec.y2 << ") s = " << rec.s << std::endl;
}
int ans = 1919810;
int n, k;
Rec rec[5];
int x[70], y[70];
void dfs(int step){
    if(step == n){
        int temp = 0;
        for(int l = 0;l < k; ++ l) temp += rec[l].s;
        // for(int l = 0;l < k; ++ l) show_rec(rec[l]);
        // std::cout << "----------------------------" << std::endl;
        ans = std::min(ans, temp);
        return;
    }

    for(int i = 0;i < k; ++ i){
        Rec rec_temp = rec[i];
        expand(rec[i], x[step], y[step]);
        bool flag = true;
        for(int j = 0;j < k; ++ j){
            if (i == j) continue;
            flag = flag && !(hasConflict(rec[i], rec[j]));
        }
        if (flag)
            dfs(step + 1);
        rec[i] = rec_temp;
    }
}
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> n >> k;
    for(int i = 0;i < 5; ++ i){
        rec[i].s = 0;
        rec[i].x1 = -1;
        rec[i].x2 = -1;
        rec[i].y1 = -1;
        rec[i].y2 = -1;
    }
    for(int i = 0;i < n; ++ i) 
        std::cin >> x[i] >> y[i];
    dfs(0);

    std::cout << ans << std::endl;
    return 0;
}