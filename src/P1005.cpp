#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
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
            for(int i = b.len - 1;i >= 0; --i){
                if(this->data[i] > b.data[i]) return true;
                else if (this->data[i] < b.data[i]) return false;
            }
            return false;
        }
        bool operator<(const LongNum& b) const{
            if(this->len != b.len)
                return this->len < b.len;
            for(int i = b.len - 1;i >= 0; --i){
                if(this->data[i] < b.data[i]) return true;
                else if (this->data[i] > b.data[i]) return false;
            }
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

inline int mat_idx(int x, int y, int rowLen){
    return x * rowLen + y;
}
inline int f_idx(int row_num, int left_picked, int right_picked, const int row_length){
    return row_num * (row_length * row_length) + left_picked * row_length + right_picked;
}
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int temp1, temp2;
    std::cin >> temp1 >> temp2;
    const int n = temp1, m = temp2;
    std::vector<LongNum> mat(n * m);
    std::vector<LongNum> f(n * (m + 1) * (m + 1));
    LongNum ans;
    for(int i = 0;i < n * m; ++ i){
        int temp;
        std::cin >> temp;
        mat[i] = LongNum(temp);
    }
    for(int l = 0;l < n; ++l){
        bool showStep;
        showStep = false;
        if (showStep)   std::cout << "Line " << l << std::endl;
        LongNum factor = LongNum(2), max_val;
        for(int i = 1;i <= m; ++i){
            if (showStep) std::cout << "Iteration: " << i << std::endl;
            for(int j = 0;j <= i; ++j){
                int k = i - j;
                int left_w = j - 1;
                int right_w = m - k;
                if(j == 0)
                    f[f_idx(l, j, k, m + 1)] = f[f_idx(l, j, k - 1, m + 1)] + mat[mat_idx(l, right_w, m)] * factor;
                else if(k == 0){
                    if (showStep){
                        std::cout << "Left_w = " << left_w << std::endl;
                        std::cout << "f[f_idx(l, j, k, m + 1)] = ";
                        f[f_idx(l, j, k, m + 1)].show();
                        std::cout << "f[f_idx(l, j - 1, k, m + 1)] = ";
                        f[f_idx(l, j - 1, k, m + 1)].show();
                        std::cout << "mat[mat_idx(l, left_w, m)] = ";
                        mat[mat_idx(l, left_w, m)].show();
                        std::cout << "factor = ";
                        factor.show();
                        std::cout << "-------------------" << std::endl;
                    }
                    f[f_idx(l, j, k, m + 1)] = f[f_idx(l, j - 1, k, m + 1)] + mat[mat_idx(l, left_w, m)] * factor;
                }
                else{
                    if (showStep){
                        std::cout << "f[f_idx(l, j, k - 1, m + 1)] = ";
                        f[f_idx(l, j, k - 1, m + 1)].show();
                        std::cout << "mat[mat_idx(l, right_w, m)] = ";
                        mat[mat_idx(l, right_w, m)].show();
                        std::cout << "factor = ";
                        factor.show();
                        std::cout << "mat * factor = ";
                        (mat[mat_idx(l, right_w, m)] * factor).show();
                        std::cout << "f[f_idx(l, j - 1, k, m + 1)] = ";
                        f[f_idx(l, j - 1, k, m + 1)].show();
                        std::cout << "mat[mat_idx(l, left_w, m)] = ";
                        mat[mat_idx(l, left_w, m)].show();
                        std::cout << "mat * factor = ";
                        (mat[mat_idx(l, left_w, m)] * factor).show();
                        std::cout << "New Combination with Left: ";
                        (f[f_idx(l, j - 1, k, m + 1)] + (mat[mat_idx(l, left_w, m)] * factor)).show();
                        std::cout << "New Combination with Right: ";
                        (f[f_idx(l, j, k - 1, m + 1)] + (mat[mat_idx(l, right_w, m)] * factor)).show();
                        std::cout << "Result of max: ";
                        LongNum temp =  std::max(
                        f[f_idx(l, j, k - 1, m + 1)] + (mat[mat_idx(l, right_w, m)] * factor),
                        f[f_idx(l, j - 1, k, m + 1)] + (mat[mat_idx(l, left_w, m)] * factor)
                        );
                        temp.show();
                    }
                    f[f_idx(l, j, k, m + 1)] = std::max(
                        f[f_idx(l, j, k - 1, m + 1)] + (mat[mat_idx(l, right_w, m)] * factor),
                        f[f_idx(l, j - 1, k, m + 1)] + (mat[mat_idx(l, left_w, m)] * factor)
                    );
                    if(showStep){
                        std::cout << "After combination: ";
                        f[f_idx(l, j, k, m + 1)].show();
                    }
                }
                if(i == m){
                    if (showStep){
                        std::cout << "Current max_val: ";
                        max_val.show();
                        std::cout << "With Len = " << max_val.len << std::endl;
                        std::cout << "New f: ";
                        f[f_idx(l, j, k, m + 1)].show();
                        std::cout << "With Len = " << f[f_idx(l, j, k, m + 1)].len << std::endl;
                        std::cout << "Max smaller: " << (max_val < f[f_idx(l, j, k, m + 1)]) << std::endl;
                    }
                    max_val = std::max(max_val, f[f_idx(l, j, k, m + 1)]);
                }
                // std::cout << "Left: " << j << " Right: " << k << " Value: ";
                // f[f_idx(l, j, k, m + 1)].show();
            }
            factor *= 2;
        }
        // std::cout << "Line " << l << " max_val: ";
        // max_val.show();
        ans = ans + max_val;
    }
    ans.show();

    
    return 0;
}