// ============================================================
// 文件：6.2_习题07_MGraph_IsExistEL.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.2.6 本节试题精选
//       二、综合应用题 第 07 题（2021 统考真题）；答案见 6.2.7（P212-P213）
// 题目：已知无向连通图 G 由顶点集 V 和边集 E 组成，|E|>0，当 G 中度为奇数的
//       顶点个数为不大于 2 的偶数时，G 存在包含所有边且长度为 |E| 的路径
//       （称为 EL 路径）。设图 G 采用邻接矩阵存储，类型定义如下，请设计算法
//       int IsExistEL(MGraph G)，判断 G 是否存在 EL 路径，若存在则返回 1，
//       否则返回 0。
// 算法思想：对于采用邻接矩阵存储的无向图，在邻接矩阵的每一行（列）中，非零
//           元素的个数为本行（列）对应顶点的度。依次计算连通图 G 中各顶点的
//           度，并记录度为奇数的顶点个数，若个数为 0 或 2，则返回 1，否则返回 0。
// 时间复杂度：O(n^2)    空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

#define MAXV 10                     //顶点数目的最大值（已定义常量）

typedef struct {                    //图的定义
    int numVertices, numEdges;      //图中实际的顶点数和边数
    char VerticesList[MAXV];        //顶点表，MAXV 为已定义常量
    int Edge[MAXV][MAXV];           //邻接矩阵
} MGraph;

int IsExistEL(MGraph G) {
    //采用邻接矩阵存储，判断图是否存在 EL 路径
    int degree, i, j, count = 0;
    for (i = 0; i < G.numVertices; i++) {
        degree = 0;
        for (j = 0; j < G.numVertices; j++)
            degree += G.Edge[i][j];         //依次计算各个顶点的度
        if (degree % 2 != 0)
            count++;                        //对度为奇数的顶点计数
    }
    if (count == 0 || count == 2)
        return 1;                           //存在 EL 路径，返回 1
    else
        return 0;                           //不存在 EL 路径，返回 0
}

// 辅助函数：初始化含 n 个顶点的空无向图 G
void InitGraph(MGraph &G, int n, const char *names) {
    G.numVertices = n;
    G.numEdges = 0;
    for (int i = 0; i < n; i++) {
        G.VerticesList[i] = names[i];
        for (int j = 0; j < n; j++)
            G.Edge[i][j] = 0;
    }
}

// 辅助函数：在无向图 G 中添加一条边 (u, v)
void AddEdge(MGraph &G, int u, int v) {
    G.Edge[u][v] = 1;
    G.Edge[v][u] = 1;
    G.numEdges++;
}

// 辅助函数：打印邻接矩阵
void PrintGraph(const MGraph &G) {
    for (int i = 0; i < G.numVertices; i++) {
        for (int j = 0; j < G.numVertices; j++)
            cout << G.Edge[i][j] << " ";
        cout << endl;
    }
}

int main() {
    // 图 G1：路径 A-B-C-D，各顶点度为 1,2,2,1，奇数度顶点共 2 个
    MGraph G1;
    InitGraph(G1, 4, "ABCD");
    AddEdge(G1, 0, 1);
    AddEdge(G1, 1, 2);
    AddEdge(G1, 2, 3);
    cout << "G1 的邻接矩阵：" << endl;
    PrintGraph(G1);
    cout << "G1 的 IsExistEL 返回值：" << IsExistEL(G1)
         << "（奇数度顶点为 2 个，存在 EL 路径）" << endl;

    // 图 G2：星形图，中心 A 与 B、C、D、E 相连，各顶点度为 4,1,1,1,1
    MGraph G2;
    InitGraph(G2, 5, "ABCDE");
    AddEdge(G2, 0, 1);
    AddEdge(G2, 0, 2);
    AddEdge(G2, 0, 3);
    AddEdge(G2, 0, 4);
    cout << "G2 的邻接矩阵：" << endl;
    PrintGraph(G2);
    cout << "G2 的 IsExistEL 返回值：" << IsExistEL(G2)
         << "（奇数度顶点为 4 个，不存在 EL 路径）" << endl;
    return 0;
}
