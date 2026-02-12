#include <iostream>
#define MAXN 200010
#define ll long long
#define INT_MIN 0x80000000
#define LL_MIN 0x8000000000000000LL
int         a[MAXN];
ll          from_leftC[MAXN];
ll          from_rightC[MAXN];
ll          from_left[MAXN];
ll          from_right[MAXN];
int         n;
ll          ans;
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    std::fill(a, a + MAXN, INT_MIN);
    std::fill(from_leftC, from_leftC + MAXN, LL_MIN);
    std::fill(from_rightC, from_rightC + MAXN, LL_MIN);
    std::fill(from_left, from_left + MAXN, LL_MIN);
    std::fill(from_right, from_right + MAXN, LL_MIN);

    std::cin >> n;
    for(int i = 0;i < n; ++ i)
        std::cin >> a[i];
    
    // 假设两段均不经过环断点0

    // 预计算断点两侧的最大连续子段和
    from_leftC[0]       = a[0];
    from_rightC[n - 1]  = a[n - 1];
    from_left[0]        = a[0];
    from_right[n - 1]   = a[n - 1];
    for(int i = 1;i < n; ++i){
        from_leftC[i]           = std::max(from_leftC[i - 1],0LL) + a[i];
        from_rightC[n - i - 1]  = std::max(from_rightC[n - i], 0LL) + a[n - i - 1];

        from_left[i]            = std::max(from_left[i - 1], from_leftC[i]);
        from_right[n - i - 1]   = std::max(from_right[n - i], from_rightC[n - i - 1]);
    }

    // 枚举两各连续子段的断点
    ans = from_left[0] + from_right[1];
    // 枚举为 [0, i]; [i + 1, n - 1]
    for(int i = 1;i < n - 1; ++ i)
        ans = std::max(ans, from_left[i] + from_right[i + 1]);
    // std::cout << "没有跨过0: " << ans << std::endl;
    // 其中一段跨过环断点0，进行反向
    ll sum = 0;
    for(int i = 0;i < n; ++ i) {
        sum += a[i];
        a[i] = -1 * a[i];
    }
    std::fill(from_leftC, from_leftC + MAXN, LL_MIN);
    std::fill(from_rightC, from_rightC + MAXN, LL_MIN);
    std::fill(from_left, from_left + MAXN, LL_MIN);
    std::fill(from_right, from_right + MAXN, LL_MIN);

    // 预计算断点两侧的最大连续子段和
    // 需要保证0点绝对不拿(规定0点必然被拿走)
    from_leftC[0]       = 0;
    from_rightC[n - 1]  = a[n - 1];
    from_left[0]        = 0;
    from_right[n - 1]   = a[n - 1];
    for(int i = 1;i < n; ++i){
        from_leftC[i]           = std::max(from_leftC[i - 1],0LL) + a[i];
        from_rightC[n - i - 1]  = std::max(from_rightC[n - i], 0LL) + a[n - i - 1];

        if (i != 1)
            from_left[i]            = std::max(from_left[i - 1], from_leftC[i]);
        else
            from_left[i]            = a[i];
        from_right[n - i - 1]   = std::max(from_right[n - i], from_rightC[n - i - 1]);
    }

    // 枚举两各连续子段的断点
    // 断点也不拿
    ll temp = from_left[1] + from_right[3];
    // 枚举为 [1, i - 1]; [i + 1, n - 1]
    for(int i = 3;i < n - 2; ++ i)
        temp = std::max(temp, from_left[i - 1] + from_right[i + 2]);
    // std::cout << "跨过0的反向: " << temp << std::endl;
    ans = std::max(ans, sum + temp);
    std::cout << ans << std::endl;
    return 0;
}