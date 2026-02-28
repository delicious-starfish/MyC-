#include <iostream>
#include <bitset>
#include <queue>

constexpr int max_state = 1 << 16;
const int   dir[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
uint16_t    prestate[max_state];
uint8_t     preop[max_state];
bool        book[max_state];
std::queue <uint16_t> q;

inline void exchange(uint16_t &state, int x1, int y1, int x2, int y2);
void    showboard(uint16_t state);
uint8_t encodeOp(int x1, int y1, int x2, int y2);
void    decodeOp(uint8_t op, int& x1, int& y1, int& x2, int& y2);
void    cntOpHis(uint16_t state, int & cnt);
void    getOpHis(uint16_t state);
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::fill(book, book + max_state, false);
    std::fill(prestate, prestate + max_state, (uint16_t)0);

    uint16_t st_st = 0;
    uint16_t ed_st = 0;
    for(int i = 0;i < 16; ++ i){
        char in;
        st_st = st_st << 1;
        std::cin >> in;
        st_st += in == '0' ? 0 : 1;
    }
    for(int i = 0;i < 16; ++ i){
        char in;
        ed_st = ed_st << 1;
        std::cin >> in;
        ed_st += in == '0' ? 0 : 1;
    }

    book[st_st] = true;
    q.push(st_st);
    while(!q.empty()){
        uint16_t cur_st = q.front();
        // std::cout << cur_st << std::endl;
        if (cur_st == ed_st) break;
        q.pop();

        for(int x = 0;x < 4; ++x)
            for(int y = 0;y < 4; ++y)
                for(int k = 0;k < 4; ++k){
                    int xx = x + dir[k][0];
                    int yy = y + dir[k][1];
                    
                    // std::cout << x << " " << y << " " << xx << " " << yy << std::endl;
                    if(xx < 0 || xx >= 4 || yy < 0 || yy >= 4) continue;
                    uint16_t new_st = cur_st;
                    exchange(new_st, x, y, xx, yy);
                    // showboard(new_st);
                    // std::cout << std::endl;
                    if(book[new_st]) continue;
                    book[new_st] = true;
                    q.push(new_st);
                    prestate[new_st] = cur_st;
                    preop[new_st]    = encodeOp(x, y, xx, yy);
                }
    }

    int cnt = 0;
    cntOpHis(ed_st, cnt);
    std::cout << cnt << std::endl;
    getOpHis(ed_st);
    
    return 0;
}

inline void exchange(uint16_t & state, int x1, int y1, int x2, int y2){
    const int index1 = 15 - (x1 * 4 + y1);
    const int index2 = 15 - (x2 * 4 + y2);

    const uint16_t mask1 = 1u << index1;
    const uint16_t mask2 = 1u << index2;

    int value1 = (state & mask1) >> index1;
    int value2 = (state & mask2) >> index2;
    
    state = (value1 != value2) ? state ^ mask1 ^ mask2 : state;
}

void showboard(uint16_t state){
    for(int i = 0;i < 4; ++ i){
        std::cout << std::bitset<4>(state >> (3 - i) * 4) << std::endl;
    }
}

uint8_t encodeOp(int x1, int y1, int x2, int y2){
    uint8_t op = 0;
    op += x1;
    op = (op << 2) + y1;
    op = (op << 2) + x2;
    op = (op << 2) + y2;
    return op;
}

void decodeOp(uint8_t op, int& x1, int& y1, int& x2, int& y2){
    constexpr uint8_t mask = 3u;
    y2 = (op & mask) + 1;
    op = op >> 2;
    x2 = (op & mask) + 1;
    op = op >> 2;
    y1 = (op & mask) + 1;
    op = op >> 2;
    x1 = (op & mask) + 1;
}

void getOpHis(uint16_t state){
    if (prestate[state] == 0) return;
    getOpHis(prestate[state]);

    int x1, x2, y1, y2;
    decodeOp(preop[state], x1, y1, x2, y2);
    std::cout << x1 << y1 << x2 << y2 << std::endl;
}

void cntOpHis(uint16_t state, int & cnt){
    if (prestate[state] == 0) return;
    cnt += 1;
    cntOpHis(prestate[state], cnt);

}