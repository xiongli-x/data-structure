// ============================================================
// 文件：6.3.1_Graph_BFS_MIN_Distance.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.3.1 广度优先搜索
//       “2. BFS 算法求解单源最短路径问题”（P216）
// 内容：BFS 求解非带权图的单源最短路径 BFS_MIN_Distance(Graph G, int u)
// 说明：d[i] 表示从 u 到 i 的最短路径（最少边数）；FirstNeighbor/NextNeighbor 为图的基本操作，
//       本例以邻接矩阵（MGraph）实现（typedef MGraph Graph）。
// 注：教材伪代码中 ∞ 在此用 INF 表示；局部变量 i、w 已补声明；
//     教材正文说明 visited[] 调用前初始化为 FALSE，main 中已按此初始化。
// 时间复杂度：O(|V|^2)（邻接矩阵存储）   空间复杂度：O(|V|)
// ============================================================
#include <iostream>
using namespace std;

#define TRUE 1
#define FALSE 0
#define MAX_VERTEX_NUM 100          //图中顶点数目的最大值
#define INF 0x3f3f3f3f              //表示 ∞

// ---------- 6.2.1 邻接矩阵存储结构（MGraph） ----------
#define MaxVertexNum 100            //顶点数目的最大值
typedef char VertexType;            //顶点对应的数据类型
typedef int EdgeType;               //边对应的数据类型
typedef struct {
    VertexType vex[MaxVertexNum];                        //顶点表
    EdgeType edge[MaxVertexNum][MaxVertexNum];           //邻接矩阵，边表
    int vexnum, arcnum;                                  //图的当前顶点数和边数
} MGraph;

typedef MGraph Graph;               //本例用邻接矩阵作为抽象图类型 Graph 的实现

// ---------- 辅助队列 ----------
typedef int ElemType;
typedef struct {
    ElemType data[MaxVertexNum];
    int front, rear;
} SqQueue;

SqQueue Q;                          //辅助队列（教材伪代码中 Q 直接使用，此处作为全局变量）

void InitQueue(SqQueue &Q) { Q.front = Q.rear = 0; }
bool QueueEmpty(SqQueue Q) { return Q.front == Q.rear; }
bool EnQueue(SqQueue &Q, ElemType x) {
    if ((Q.rear + 1) % MaxVertexNum == Q.front) return false;
    Q.data[Q.rear] = x;
    Q.rear = (Q.rear + 1) % MaxVertexNum;
    return true;
}
bool DeQueue(SqQueue &Q, ElemType &x) {
    if (Q.front == Q.rear) return false;
    x = Q.data[Q.front];
    Q.front = (Q.front + 1) % MaxVertexNum;
    return true;
}

// ---------- 全局数组与图 ----------
bool visited[MAX_VERTEX_NUM];       //访问标记数组
int d[MaxVertexNum];                //d[i] 表示从 u 到 i 的最短路径
MGraph G;

// ---------- 图的两个基本操作：FirstNeighbor / NextNeighbor（邻接矩阵实现） ----------
int FirstNeighbor(MGraph G, int v) {            //求 v 的第一个邻接顶点，不存在返回 -1
    for (int w = 0; w < G.vexnum; w++)
        if (G.edge[v][w] == 1) return w;
    return -1;
}

int NextNeighbor(MGraph G, int v, int w) {      //求 v 的邻接顶点中位于 w 之后的下一个，不存在返回 -1
    for (int k = w + 1; k < G.vexnum; k++)
        if (G.edge[v][k] == 1) return k;
    return -1;
}

// ---------- 教材 P216 代码框：BFS 求解单源最短路径 ----------
void BFS_MIN_Distance(Graph G, int u) {
    //d[i]表示从 u 到 i 的最短路径
    int i, w;
    for (i = 0; i < G.vexnum; ++i)
        d[i] = INF;                     //初始化路径长度
    visited[u] = TRUE; d[u] = 0;
    EnQueue(Q, u);
    while (!QueueEmpty(Q)) {            //BFS 算法主过程
        DeQueue(Q, u);                  //队头元素 u 出队
        for (w = FirstNeighbor(G, u); w >= 0; w = NextNeighbor(G, u, w))
            if (!visited[w]) {          //w 为 u 的尚未访问的邻接顶点
                visited[w] = TRUE;      //设已访问标记
                d[w] = d[u] + 1;        //路径长度加 1
                EnQueue(Q, w);          //顶点 w 入队
            }
    }
}

// ---------- 辅助函数：建立并打印教材图 6.11 的无向图（非带权图） ----------
void BuildMGraph() {                            //教材图 6.11 的无向图：顶点 a~h
    const char *name = "abcdefgh";
    G.vexnum = 8; G.arcnum = 8;
    for (int i = 0; i < G.vexnum; i++) {
        G.vex[i] = name[i];
        for (int j = 0; j < G.vexnum; j++) G.edge[i][j] = 0;
    }
    int edges[][2] = {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}, {2, 6}, {3, 4}, {4, 7}};
    for (int k = 0; k < 8; k++) {
        G.edge[edges[k][0]][edges[k][1]] = 1;
        G.edge[edges[k][1]][edges[k][0]] = 1;
    }
}

int main() {
    BuildMGraph();
    for (int i = 0; i < G.vexnum; i++) visited[i] = FALSE;
    InitQueue(Q);
    BFS_MIN_Distance(G, 0);         //以顶点 a 为源点求单源最短路径
    cout << "以顶点 a 为源点，各顶点到 a 的最短路径长度（边数）：" << endl;
    for (int i = 0; i < G.vexnum; i++)
        cout << "  " << G.vex[i] << " : " << d[i] << endl;
    return 0;
}
