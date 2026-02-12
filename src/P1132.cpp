#include <iostream>
#include <queue>
#define MAXN 100005

struct genNum{
    // 倒序放置
    char value_10[6];
    int value;
    int len;
};

int                 f[MAXN];
int                 s;
int                 m;
std::queue <genNum> q;

int check_extract(genNum num){
    // 检查是否合法
    int temp = num.value;
    int len = 0;
    while(temp > 0){
        if(num.value_10[len] != temp % 10) std::cout << "value_10与value失配!" << std::endl;
        len += 1;
        temp /= 10;
    }
    if (len != num.len) std::cout << "数值长度失配!" << std::endl;
    return num.value;
}

void do_generation(int start_num){
    int temp = start_num;
    genNum initial;
    initial.len = 0;
    initial.value = start_num;
    while(temp > 0){
        initial.value_10[initial.len] = temp % 10;
        initial.len += 1;
        temp /= 10;
    }
    int max_len = initial.len;
    q.push(initial);
    f[start_num] = 0;

    while(!q.empty()){
        genNum curNum = q.front();
        std::cout << "当前的源数为" << check_extract(curNum) << std::endl;
        q.pop();

        // 交换生成
        for(int i = 0;i < curNum.len - 1; ++ i)
            for(int j = i + 1;j < curNum.len; ++ j){
                int new_value = 0;
                for(int k = curNum.len - 1;k >= 0; -- k){
                    new_value *= 10;
                    if(k == i)      new_value += curNum.value_10[j];
                    else if(k == j) new_value += curNum.value_10[i];
                    else            new_value += curNum.value_10[k];
                }
                if (f[new_value] != -1) continue;
                genNum newNum;
                newNum.len          = curNum.len;
                newNum.value        = new_value;
                for(int i = 0;i < curNum.len; ++ i)
                    newNum.value_10[i] = curNum.value_10[i];
                std::swap(newNum.value_10[i], newNum.value_10[j]);
                // std::cout << "交换生成" << check_extract(newNum) << std::endl;
                q.push(newNum);
                f[new_value] = f[curNum.value] + 1;
            }
        
        // 删数生成
        if (curNum.len > 1){
            for(int i = 0;i < curNum.len; ++ i){
                int new_value = 0;
                for(int k = curNum.len - 1;k >= 0; -- k){
                    if(k == i) continue;
                    new_value *= 10;
                    new_value += curNum.value_10[k];
                }
                if (f[new_value] != -1) continue;
                genNum newNum;
                newNum.value = new_value;
                newNum.len = 0;
                for(int k = 0;k < curNum.len; ++ k){
                    if(k == i) continue;
                    newNum.value_10[newNum.len ++] = curNum.value_10[k];
                }
                std::cout << "删数生成" << check_extract(newNum) << std::endl;
                q.push(newNum);
                f[new_value] = f[curNum.value] + 1;

            }
        }

        // 插数生成
        if(curNum.len < max_len){
            if(curNum.value == 16)
                std::cout << "发现目标" << std::endl;
            int base = 10;
            for(int i = 0;i < curNum.len - 1; ++ i){
                if (curNum.value_10[i] - 1 <= curNum.value_10[i + 1]) continue;
                int new_value = 0;
                for(int k = curNum.len - 1;k >= 0; -- k){
                    new_value *= 10;
                    if(k == i){
                        new_value += curNum.value_10[k];
                        new_value *= 10;
                    }
                    new_value += curNum.value_10[k];
                }
                genNum newNum;
                newNum.value = new_value;
                newNum.len = 0;
                int temp = new_value;
                while(temp > 0){
                    newNum.value_10[newNum.len ++] = temp % 10;
                    temp /= 10;
                }
                for(int k = curNum.value_10[i + 1] + 1;k < curNum.value_10[i]; ++ k){
                    newNum.value -= base;
                    newNum.value_10[i + 1] -= 1;
                    // std::cout << "插数候选" << newNum.value << std::endl;
                    if (f[newNum.value] != -1) continue;
                    f[newNum.value] = f[curNum.value] + 1;
                    // std::cout << "插数生成" << check_extract(newNum) << std::endl;
                    q.push(newNum);
                }
                base *= 10;
            }
        }
    }
}

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::fill(f, f + MAXN, -1);
    std::cin >> s;
    std::cin >> m;

    // 填表
    do_generation(s);


    for(int i = 0;i < m; ++ i){
        int temp;
        std::cin >> temp;
        std::cout << f[temp] << std::endl;;
    }

    // for(int i = 0;i < s*2; ++ i){
    //     std::cout << i << ": " << f[i] << std::endl;
    // }

    return 0;
}