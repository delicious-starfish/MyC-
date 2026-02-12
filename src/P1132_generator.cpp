#include <iostream>
#include <random>
// 随机种子
std::mt19937 gen(std::random_device{}());
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uniform_int_distribution<int> dice(101, 250);
    int n = dice(gen);

    std::cout << n << std::endl << 40 << std::endl;
    std::uniform_int_distribution<int> dice2(1, n);
    for(int i = 0;i < 40; ++ i){
        int temp = dice2(gen);
        std::cout << temp << std::endl;
    }

    return 0;
}