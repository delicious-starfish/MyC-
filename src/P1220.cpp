#include <iostream>
#define MAXN 128
#define MAXLAMP 64

struct Lamp{
    int pos;
    int powc;
};

int         n;
int         c;
int         f[MAXLAMP][MAXLAMP][2];
int         wsum[MAXLAMP];
Lamp        lamp[MAXLAMP];
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> n >> c;
    for(int i = 0;i < n; ++ i){
        std::cin >> lamp[i].pos >> lamp[i].powc;
        wsum[i] = i == 0 ? lamp[i].powc : wsum[i-1] + lamp[i].powc;
    }
    // for(int i = 0;i < n; ++ i) std::cout << wsum[i] << " ";
    // std::cout << std::endl;
    std::fill(&f[0][0][0], &f[0][0][0] + MAXLAMP * MAXLAMP * 2, 0x3fffffff);
    f[c-1][c-1][0] = f[c-1][c-1][1] = 0;

    for(int i = c-1;i < n; ++ i)
        for(int j = c - 1;j >= 0; -- j){
            if (i == j) continue;
            // std::cout << "----------------" << std::endl;
            // std::cout << i << " " << j << std::endl;
            // std::cout << "i, j + 1 " << i << " " << j + 1 << std::endl;
            // std::cout << "i - 1, j " << i - 1 << " " << j << std::endl;
            
            f[i][j][0] = std::min(
                f[i][j+1][0] + (lamp[j+1].pos - lamp[j].pos) * (wsum[n - 1] - wsum[i] + wsum[j]),
                f[i][j+1][1] + (lamp[i].pos - lamp[j].pos) * (wsum[n - 1] - wsum[i] + wsum[j])
            );
            int rhs = j == 0 ? 0 : wsum[j - 1];
            f[i][j][1] = std::min(
                f[i-1][j][0] + (lamp[i].pos - lamp[j].pos) * (wsum[n - 1] - wsum[i-1] + rhs),
                f[i-1][j][1] + (lamp[i].pos - lamp[i-1].pos) * (wsum[n - 1] - wsum[i-1] + rhs)
            );
            // std::cout << "f[" << i <<  "][" << j <<  "][0, 1] = [" << f[i][j][0] << ", " << f[i][j][1] << "]" << std::endl; 
            // std::cout << "----------------" << std::endl; 
        }

    std::cout << std::min(f[n-1][0][0], f[n-1][0][1]) << std::endl; 
    
    return 0;
}