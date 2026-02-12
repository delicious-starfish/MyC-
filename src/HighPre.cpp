#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <random>
#define MAX_LEN 30
class LongNum {
public:
    int len;

private:
    std::vector <int> data; 

public:
    LongNum() : data(MAX_LEN) {this->len = 0;}
    LongNum(int num) : data(MAX_LEN) {
        int len = 0;
        while(num > 0){
            data[len++] = num % 10;
            num /= 10;
        }
        this->len = len;
    }
    void show(){
        for(int i = this->len - 1; i >= 0; --i){
            std::cout << this->data[i];
        }
        if (this->len == 0) std::cout << "0";
        std::cout << "\n";
    }
    LongNum operator+(const LongNum& b) const{
        // std::cout << "Entering Add" << "\n";
        LongNum result;
        int len = std::max(b.len, this->len);
        for(int i = 0;i < len; ++i){
            int temp = this->data[i] + b.data[i] + result.data[i];
            // std::cout << this->data[i] << " Add " << b.data[i] << " get " << temp <<"\n";
            if (temp >= 10){
                temp -= 10;
                result.data[i + 1] += 1;  
            }
            result.data[i] = temp;
        }
        int last_idx = len - 1;
        int temp = result.data[len - 1];
        while(len <= MAX_LEN){
            if (temp > 0) last_idx = len - 1;
            if(temp >= 10){
                result.data[len] += temp / 10;
                result.data[len - 1] = temp % 10;
            }
            len ++;
            temp = result.data[len - 1];
        }
        if (last_idx >= MAX_LEN){
            std::cout << "Error: Length of LongNum is too long\n";
            exit(1);
        }
        result.len = last_idx + 1;
        return result;
    }
    LongNum& operator+=(const LongNum &b) {
        int len = std::max(b.len, this->len);
        for(int i = 0;i < len; ++i){
            int temp = this->data[i] + b.data[i];
            if (temp >= 10){
                temp -= 10;
                this->data[i + 1] += 1;
            }
            this->data[i] += temp;
        }
        len --;
        int temp = this->data[len];
        while(temp > 0 && len <= MAX_LEN){
            if(temp >= 10){
                this->data[len + 1] += temp / 10;
                this->data[len] = temp % 10;
            }
            len ++;
            temp = this->data[len];
        }
        if (len >= MAX_LEN){
            std::cout << "Error: Length of LongNum is too long\n";
            exit(1);
        }
        this->len = len;
        return *this;
    }
    LongNum operator*(const LongNum& b) const{
        LongNum result;
        int len1 = this->len;
        int len2 = b.len;
        for(int i = 0;i < len1; ++i)
            for(int j = 0;j < len2; ++j){
                int idx = i + j;
                result.data[idx] += this->data[i] * b.data[j]; 
            }
        int len = 1;
        int last_idx = -1;
        int temp = result.data[len - 1];
        while(len <= MAX_LEN){
            if (temp > 0) last_idx = len - 1;
            if(temp >= 10){
                result.data[len] += temp / 10;
                result.data[len - 1] = temp % 10;
            }
            len ++;
            temp = result.data[len - 1];
        }
        if (last_idx >= MAX_LEN){
            std::cout << "Error: Length of LongNum is too long\n";
            exit(1);
        }
        result.len = last_idx + 1;
        return result;
    }
    bool operator>(const LongNum& b) const{
        if(this->len != b.len)
            return this->len > b.len;
        for(int i = b.len - 1;i >= 0; --i)
            if(this->data[i] > b.data[i]) return true;
        return false;
    }
    bool operator<(const LongNum& b) const{
        if(this->len != b.len)
            return this->len < b.len;
        for(int i = b.len - 1;i >= 0; --i)
            if(this->data[i] < b.data[i]) return true;
        return false;
    }

    LongNum& operator*=(const int b) {
        int len = this->len;
        for(int i = 0;i < len; ++ i){
            int temp = this->data[i];
            temp *= b;
            if(temp >= 10){
                this->data[i + 1] += temp / 10;
                temp = temp % 10;
            }  
            this->data[i] = temp;
        }
        int temp = this->data[len];
        while(temp > 0 && len <= MAX_LEN){
            if(temp >= 10){
                this->data[len + 1] += temp / 10;
                this->data[len] = temp % 10;
            }
            len ++;
            temp = this->data[len];
        }
        if (len >= MAX_LEN){
            std::cout << "Error: Length of LongNum is too long\n";
            exit(1);
        }
        this->len = len;
        return *this;
    }

    bool operator==(const int a) const{
        int b = a;
        int cnt = 0;
        while(b > 0 && cnt < this->len){
            // std::cout << b % 10 << " " << this->data[cnt] << std::endl;
            if(b % 10 != this->data[cnt]) return false;
            b /= 10;
            cnt ++;
        }
        if(b > 0 || cnt < this->len) return false;
        return true;
    }
};

int test_add(int seed){
    std::mt19937 rng(seed);
    int a = rng() % 1000000000;
    int b = rng() % 1000000000;
    LongNum a_num(a);
    LongNum b_num(b);
    LongNum result = a_num + b_num;
    if(result == a + b) return true;
    result.show();
    std::cout << a << " + " << b << " = " << a + b << std::endl;
    return false;
}
int test_mul(int seed){
    std::mt19937 rng(seed);
    int a = rng() % 10000;
    int b = rng() % 10000;
    LongNum a_num(a);
    LongNum b_num(b);
    LongNum result = a_num * b_num;
    if(result == a * b) return true;
    result.show();
    std::cout << a << " * " << b << " = " << a * b << std::endl;
    return false;
}
int main(){
    int seed = 1;
    int cnt1 = 0, cnt2 = 0;
    // std::cout << test_add(3) << std::endl;
    // return 0;
    for(int i = 0;i < 10000; ++i){
        if(! test_add(seed)){
            std::cout << "Add test failed at seed " << seed << std::endl;
            break;
        }
        if(! test_mul(seed)){
            std::cout << "Mul test failed at seed " << seed << std::endl;
            break;
        }
        seed ++;
    }
    return 0;
}
