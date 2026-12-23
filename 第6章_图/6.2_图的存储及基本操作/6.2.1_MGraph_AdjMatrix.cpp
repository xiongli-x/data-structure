// ============================================================
// 文件：6.2.1_MGraph_AdjMatrix.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.2.1 邻接矩阵法（P202）
// 内容：图的邻接矩阵存储结构定义 MGraph
// 说明：邻接矩阵存储方法通过一个一维数组存储图中顶点的信息，并用一个二维
//       数组存储边的信息（各顶点之间的邻接关系）。顶点数为 n 的图 G 的邻接
//       矩阵是 n×n 的；无向图的邻接矩阵一定是对称矩阵。
// 时间复杂度：O(n^2)（建立/遍历邻接矩阵）   空间复杂度：O(n^2)
// ============================================================
#include <iostream>
using namespace std;

#define MaxVertexNum 100        //顶点数目的最大值
typedef char VertexType;        //顶点对应的数据类型
typedef int EdgeType;           //边对应的数据类型
typedef struct{
    VertexType vex[MaxVertexNum];                   //顶点表
    EdgeType edge[MaxVertexNum][MaxVertexNum];      //邻接矩阵，边表
    int vexnum, arcnum;                             //图的当前顶点数和边数
}MGraph;

// 辅助函数：在无向图 G 中添加一条边 (u, v)
void AddEdge(MGraph &G, int u, int v) {
    G.edge[u][v] = 1;
    G.edge[v][u] = 1;
    G.arcnum++;
}

int main() {
    MGraph G;
    G.vexnum = 4;
    G.arcnum = 0;
    // 顶点：A B C D
    G.vex[0] = 'A'; G.vex[1] = 'B'; G.vex[2] = 'C'; G.vex[3] = 'D';
    for (int i = 0; i < G.vexnum; i++)              // 初始化邻接矩阵
        for (int j = 0; j < G.vexnum; j++)
            G.edge[i][j] = 0;

    // 无向图的边：A-B、A-C、B-D、C-D
    AddEdge(G, 0, 1);
    AddEdge(G, 0, 2);
    AddEdge(G, 1, 3);
    AddEdge(G, 2, 3);

    cout << "无向图 G 的顶点数：" << G.vexnum << "，边数：" << G.arcnum << endl;
    cout << "顶点表：";
    for (int i = 0; i < G.vexnum; i++) cout << G.vex[i] << " ";
    cout << endl;

    cout << "邻接矩阵：" << endl;
    cout << "    ";
    for (int i = 0; i < G.vexnum; i++) cout << G.vex[i] << " ";
    cout << endl;
    for (int i = 0; i < G.vexnum; i++) {
        cout << "  " << G.vex[i] << " ";
        for (int j = 0; j < G.vexnum; j++)
            cout << G.edge[i][j] << " ";
        cout << endl;
    }

    // 无向图第 i 行非零元素个数即为顶点 i 的度 TD(vi)
    cout << "各顶点的度：";
    for (int i = 0; i < G.vexnum; i++) {
        int deg = 0;
        for (int j = 0; j < G.vexnum; j++)
            deg += G.edge[i][j];
        cout << G.vex[i] << "=" << deg << " ";
    }
    cout << endl;
    return 0;
}
