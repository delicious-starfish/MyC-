#include <iostream>
#include <cstring>
#include <cmath>
#include <iomanip>
#define MAXN 410
struct heapNode{
    double length;
    int mapNodeId;
};

class Heap{
public:
heapNode* head;
int length;
// 向堆中插入新元素
// int mapId: 新元素在图中的编号
// double nodeLength: 新元素距离起点的距离
void insert(int mapId, double nodeLength){
    if(nodeIds[mapId] != -1){
        std::cout << "堆错误：插入已存在值" << std::endl;
        return;
    }
    if(length >= MAXN){
        std::cout << "Heap Error: Inserting a Full Heap." << std::endl;
        return;
    }
    nodes[length].length        = nodeLength;
    nodes[length].mapNodeId     = mapId;
    nodeIds[mapId]              = length;
    length ++;

    // swift-up
    int nodeId                  = length - 1;
    int fatherId                = (nodeId - 1) / 2;
    while(nodeId > 0 && nodes[fatherId].length > nodes[nodeId].length){
        int fatherMapId         = nodes[fatherId].mapNodeId;
        nodeIds[fatherMapId]    = nodeId;
        nodeIds[mapId]          = fatherId;

        std::swap(nodes[nodeId], nodes[fatherId]);
        nodeId                  = fatherId;
        fatherId                = (nodeId - 1) / 2;
    } 
}
// 修改堆中已有元素
// int mapId: 旧元素在图中的编号
// double nodeLength: 旧元素的新值
void modify(int mapId, double nodeLength){
    if(nodeIds[mapId] == -1){
        std::cout << "堆错误：修改元素不存在" << std::endl;
        return;
    }
    int nodeId          =           nodeIds[mapId];
    bool swift_up       =           nodeLength < nodes[nodeId].length;
    nodes[nodeId].length=           nodeLength;

    // swift-up
    if (swift_up){
        int fatherId                = (nodeId - 1) / 2;
        while(nodeId > 0 && nodes[fatherId].length > nodes[nodeId].length){
            int fatherMapId         = nodes[fatherId].mapNodeId;
            nodeIds[fatherMapId]    = nodeId;
            nodeIds[mapId]          = fatherId;

            std::swap(nodes[nodeId], nodes[fatherId]);
            nodeId                  = fatherId;
            fatherId                = (nodeId - 1)/ 2;
            if(fatherId < 0) break;
        } 
    } else {
        // swift-down
        int minChildId = -1;
        if (nodeId * 2 + 1 >= length)
            minChildId = -1;
        else if (nodeId * 2 + 2 >= length)
            minChildId = nodeId * 2 + 1;
        else
            minChildId = (nodes[nodeId * 2 + 2].length > nodes[nodeId * 2 + 1].length) ? nodeId * 2 + 1 : nodeId * 2 + 2;

        if (minChildId == -1) return;
        while(nodes[nodeId].length > nodes[minChildId].length){
            int childMapId         = nodes[minChildId].mapNodeId;
            nodeIds[childMapId]    = nodeId;
            nodeIds[mapId]          = minChildId;

            std::swap(nodes[nodeId], nodes[minChildId]);
            nodeId                  = minChildId;
            if (nodeId * 2 + 1 >= length)
                minChildId = -1;
            else if (nodeId * 2 + 2 >= length)
                minChildId = nodeId * 2 + 1;
            else
                minChildId = (nodes[nodeId * 2 + 2].length > nodes[nodeId * 2 + 1].length) ? nodeId * 2 + 1 : nodeId * 2 + 2;

            if (minChildId == -1) break;
        }
    } 

}
void insertOrModify(int mapId, double nodeLength){
    if (nodeIds[mapId] == -1) this->insert(mapId, nodeLength);
    else this->modify(mapId, nodeLength);
}
void popHead(){
    int headMapId           = nodes[0].mapNodeId;
    nodeIds[headMapId]      = -1;
    std::swap(nodes[0], nodes[length - 1]);

    nodeIds[nodes[0].mapNodeId] = 0;
    length --;
    if (length == 0) return;
    // swift-down
    int nodeId = 0;
    headMapId = nodes[0].mapNodeId;
    int minChildId = -1;
    if (nodeId * 2 + 1 >= length)
        minChildId = -1;
    else if (nodeId * 2 + 2 >= length)
        minChildId = nodeId * 2 + 1;
    else
        minChildId = (nodes[nodeId * 2 + 2].length > nodes[nodeId * 2 + 1].length) ? nodeId * 2 + 1 : nodeId * 2 + 2;

    if (minChildId == -1) return;

    while(nodes[nodeId].length > nodes[minChildId].length){
        int childMapId         = nodes[minChildId].mapNodeId;
        nodeIds[childMapId]    = nodeId;
        nodeIds[headMapId]         = minChildId;

        std::swap(nodes[nodeId], nodes[minChildId]);
        nodeId                  = minChildId;
        if (nodeId * 2 + 1 >= length)
            minChildId = -1;
        else if (nodeId * 2 + 2 >= length)
            minChildId = nodeId * 2 + 1;
        else
            minChildId = (nodes[nodeId * 2 + 2].length > nodes[nodeId * 2 + 1].length) ? nodeId * 2 + 1 : nodeId * 2 + 2;

        if (minChildId == -1) break;
    }
}
void reset(){
    length = 0;
    memset(nodeIds, -1, sizeof(int) * MAXN);
    for(int i = 0;i < MAXN; ++ i){
        nodes[i].mapNodeId = -1;
        nodes[i].length= -1.0;
    }
    head = &nodes[0];
}
Heap()          :           length(0), head(nullptr) {
    nodes       =           new heapNode[MAXN];
    nodeIds     =           new int[MAXN];
    memset(nodeIds, -1, sizeof(int) * MAXN);
    for(int i = 0;i < MAXN; ++ i){
        nodes[i].mapNodeId = -1;
        nodes[i].length= -1.0;
    }
    head = &nodes[0];
}
private:
heapNode* nodes;
int* nodeIds; //mapp id -> heap id
};
void dijstra(int u0, double mapp[MAXN][MAXN], double ans[MAXN], int n, Heap& heap){
    heap.reset();
    heap.insertOrModify(u0, 0);
    bool book[MAXN];
    std::fill(book, book + MAXN, false);
    std::fill(ans, ans + MAXN, double(-1.0));
    ans[u0] = 0;
    while(heap.length > 0){
        double minLen  = heap.head->length;
        int u       = heap.head->mapNodeId;
        heap.popHead();
        book[u] = true;
        for(int i = 0;i < n; ++ i){
            if (book[i]) continue;
            if(mapp[u][i] >= 1e18) continue;

            double nRoute_length = minLen + mapp[u][i];
            if (ans[i] == -1.0 || nRoute_length < ans[i]){
                ans[i] = nRoute_length;
                heap.insertOrModify(i, nRoute_length);
            }
        }
    }
}

inline double distance(int x1, int y1, int x2, int y2){
    double dis_x = x2 - x1;
    double dis_y = y2 - y1;
    return sqrt(dis_x * dis_x + dis_y * dis_y);
}

inline int vec_dot(int v1X, int v1Y, int v2X, int v2Y){
    return v1X * v2X + v1Y * v2Y;
}

inline double min_4(double a, double b, double c, double d){
    return std::min(std::min(a, b), std::min(c, d));
}

inline void get_forth_point(int x1, int y1, int x2, int y2, int x3, int y3, int& x4, int& y4){
    int v1X = x1 - x2; int v1Y = y1 - y2;
    int v2X = x2 - x3; int v2Y = y2 - y3;
    int v3X = x3 - x1; int v3Y = y3 - y1;

    // 三个结果中有一个是0, 那个就是三个点构成的直角的顶点
    int dot1      = vec_dot(v1X, v1Y, v2X, v2Y);
    int dot2      = vec_dot(v2X, v2Y, v3X, v3Y);
    int dot3      = vec_dot(v3X, v3Y, v1X, v1Y);

    if (dot1 == 0){
        x4 = x1 + x3 - x2;
        y4 = y1 + y3 - y2;
    } else if (dot2 == 0){
        x4 = x1 + x2 - x3;
        y4 = y1 + y2 - y3;
    } else if (dot3 == 0){
        x4 = x3 + x2 - x1;
        y4 = y3 + y2 - y1;        
    } else {
        std::cout << "假设错误!" << std::endl;
        x4 = -1;
        y4 = -1;
    }
}
double          mapp[MAXN][MAXN];
int main(){
    int     n;                  // 城市个数
    int     A;                  // 起点城市
    int     B;                  // 终点城市
    double  ans[MAXN];          // Dijstra结果
    int     x[MAXN];            // 机场X坐标
    int     y[MAXN];            // 机场Y坐标
    double  minCost = -1.0;     // 单次旅行最便宜价格
    int     L;                  // 数据组数
    int     t;                  // 机票单位里程价格
    Heap    heap{};             // 加速Dijstra用的堆

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> L;
    for(int l = 0;l < L; ++ l){
        std::cin >> n >> t >> A >> B;
        // 初始化
        minCost = -1.0;
        std::fill(&mapp[0][0], &mapp[0][0] + MAXN * MAXN, 1e18);
        for(int i = 0;i < n * 4; ++ i) 
            mapp[i][i] = 0.0;

        // 输入地图信息, 计算mapp
        for (int i = 0;i < n; ++ i){
            int x1, x2, x3, y1, y2, y3, T, x4, y4;
            std::cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> T;
            get_forth_point(x1, y1, x2, y2, x3, y3, x4, y4);
            x[4 * i]        = x1; y[4 * i]      = y1;
            x[4 * i + 1]    = x2; y[4 * i + 1]  = y2;
            x[4 * i + 2]    = x3; y[4 * i + 2]  = y3;
            x[4 * i + 3]    = x4; y[4 * i + 3]  = y4;
            
            double cost = T * distance(x1, y1, x2, y2);
            mapp[4 * i + 1][4 * i]      = cost;
            mapp[4 * i][4 * i + 1]      = cost;
            cost        = T * distance(x1, y1, x3, y3);
            mapp[4 * i][4 * i + 2]      = cost;
            mapp[4 * i + 2][4 * i]      = cost;
            cost        = T * distance(x1, y1, x4, y4);
            mapp[4 * i][4 * i + 3]      = cost;
            mapp[4 * i + 3][4 * i]      = cost;
            cost        = T * distance(x2, y2, x3, y3);
            mapp[4 * i + 1][4 * i + 2]  = cost;
            mapp[4 * i + 2][4 * i + 1]  = cost;
            cost        = T * distance(x2, y2, x4, y4);
            mapp[4 * i + 1][4 * i + 3] = cost;
            mapp[4 * i + 3][4 * i + 1] = cost;
            cost        = T * distance(x3, y3, x4, y4);
            mapp[4 * i + 2][4 * i + 3]  = cost;
            mapp[4 * i + 3][4 * i + 2]  = cost;

            for(int j = 0;j < 4 * i; ++ j){
                for(int k = 0;k < 4; ++ k){
                    cost            = t * distance(x[j], y[j], x[i * 4 + k], y[i * 4 + k]);
                    mapp[k + i * 4][j]  = cost;
                    mapp[j][k + i * 4]  = cost;
                }
            }
        }
        // 检查机场坐标计算情况
        // for(int i = 0;i < n; ++ i){
        //     std::cout << "城市" << i + 1<< ": " << std::endl;
        //     for(int k = 0;k < 4; ++ k){
        //         std::cout << "(" << x[i * 4 + k] << "," << y[i * 4 + k] << ");";
        //     }
        //     std::cout << std::endl;
        // }

        // 检查直达路费预处理情况
        // for(int i = 0;i < n * 4; ++ i){
        //     for(int j = 0;j < n * 4; ++j)
        //         std::cout << mapp[i][j] << ", ";
        //     std::cout << std::endl;
        // }



        // 进行4次最短路，求最短的路费
        // A -> B 即A的四座机场到B的四座机场
        int end_id      = (B - 1) * 4;
        int start_id    = (A - 1) * 4;
        dijstra(start_id, mapp, ans, 4 * n, heap);
        minCost         = min_4(ans[end_id], ans[end_id + 1], ans[end_id + 2], ans[end_id + 3]);
        dijstra(start_id + 1, mapp, ans, 4 * n, heap);
        minCost         = std::min(minCost, min_4(ans[end_id], ans[end_id + 1], ans[end_id + 2], ans[end_id + 3]));
        dijstra(start_id + 2, mapp, ans, 4 * n, heap);
        minCost         = std::min(minCost, min_4(ans[end_id], ans[end_id + 1], ans[end_id + 2], ans[end_id + 3]));
        dijstra(start_id + 3, mapp, ans, 4 * n, heap);
        minCost         = std::min(minCost, min_4(ans[end_id], ans[end_id + 1], ans[end_id + 2], ans[end_id + 3]));

        std::cout << std::fixed << std::setprecision(1) << minCost << std::endl;

    }


    return 0;
}