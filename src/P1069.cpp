#include <iostream>
#include <vector>
#define MAXN 30000
int                 primes[MAXN];
int                 primeNum;
int                 m1;
int                 m2;
int                 n;
int                 ans;
bool                isPrime[MAXN];
std::vector<int>    factors;
std::vector<int>    powers;

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::fill(primes, primes + MAXN, 0);
    std::fill(isPrime, isPrime + MAXN, true);

    // 进行素数筛预计算
    isPrime[0]      = false;
    isPrime[1]      = false;
    primeNum        = 0;
    ans             = -1;
    for(int i = 0;i < MAXN; ++ i){
        if(isPrime[i]){
            for(int j = 2;j * i < MAXN; ++ j)
                isPrime[j * i] = false;
            primes[primeNum ++] = i;
        }
    }

    // 拆解试管数
    std::cin >> n;
    std::cin >> m1 >> m2;

    if (m1 == 1){
        std::cout << "0" << std::endl;
        return 0;
    }

    // std::cout << "素数如下:" << std::endl;
    // for(int i = 0;i < primeNum; ++ i)
    //     std::cout << primes[i] << ", ";
    // std::cout << std::endl;
    int temp_m1 = m1;
    for(int i = 0;i < primeNum; ++ i){
        if (temp_m1 == 1 || temp_m1 == 0)     break;
        if (temp_m1 % primes[i] == 0){
            factors.push_back(primes[i]);
            powers.push_back(0);
        }
        while(temp_m1 % primes[i] == 0){
            temp_m1 = temp_m1 / primes[i];
            powers[powers.size() - 1] += 1;
        }
    }
    for (int i = 0;i < powers.size(); ++ i)
        powers[i] = powers[i] * m2;

    // 检测拆分的正确性
    // long long temp      = 1;
    // for (int i = 0;i < factors.size(); ++ i){
    //     for (int j = 0;j < powers[i]; ++ j)
    //         temp *= factors[i];
    // }
    // if (m1 == temp) std::cout << "切分正确!" << std::endl;
    // else    std::cout << "切分错误!" << std::endl;
    long long s;
    for (int i = 0;i < n; ++ i){
        std::cin >> s;
        int count           = 0;
        int t               = -1;
        long long s_temp    = s;
        // 进行素因数拆解
        // 拆出来的F应该包含factor的东西
        for(int j = 0;j < primeNum; ++ j){
            if (s_temp == 1 || s_temp == 0) break;
            if (count >= powers.size()) break;
            if (s_temp % primes[j] == 0){
                int factor_power = 0;
                while(s_temp % primes[j] == 0){
                    s_temp = s_temp / primes[j];
                    factor_power += 1;
                }

                // 此时意味着需要计算t
                if (primes[j] == factors[count]){
                    if (powers[count]%factor_power == 0)
                        t = std::max(t, powers[count]/factor_power);
                    else 
                        t = std::max(t, powers[count]/factor_power + 1);
                    count += 1;
                }
            }
        }

        // 判断答案是否存在
        if (count >= powers.size())
            if(ans == -1)   ans = t;
            else            ans = std::min(t, ans);
    }
    
    std::cout << ans << std::endl;
    return 0;
}