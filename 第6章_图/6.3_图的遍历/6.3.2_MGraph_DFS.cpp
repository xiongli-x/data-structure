// ============================================================
// 文件：6.3.2_MGraph_DFS.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.3.2 深度优先搜索（P217）
// 内容：基于邻接矩阵的深度优先搜索 DFS(MGraph G, int i)
// 说明：教材伪代码中的 TRUE/FALSE、visit(i) 在此补全为可编译的 C++ 实现。
// 注：教材伪代码中局部变量 j 未声明，已补 int j;
// 时间复杂度：O(|V|^2)（邻接矩阵存储）   空间复杂度：O(|V|)（递归工作栈）
// ============================================================
#include <iostream>
using namespace std;

#define TRUE 1
#define FALSE 0
#define MAX_VERTEX_NUM 100          //图中顶点数目的最大值

// ---------- 6.2.1 邻接矩阵存储结构（MGraph） ----------
#define MaxVertexNum 100            //顶点数目的最大值
typedef char VertexType;            //顶点对应的数据类型
typedef int EdgeType;               //边对应的数据类型
typedef struct {
    VertexType vex[MaxVertexNum];                        //顶点表
    EdgeType edge[MaxVertexNum][MaxVertexNum];           //邻接矩阵，边表
    int vexnum, arcnum;                                  //图的当前顶点数和边数
} MGraph;

// ---------- 全局访问标记数组与图 ----------
bool visited[MAX_VERTEX_NUM];       //访问标记数组
MGraph G;

void visit(int v) {                 //访问顶点 v（教材中为抽象操作 visit(i)，此处输出顶点数据）
    cout << G.vex[v] << " ";
}

// ---------- 教材 P217 代码框：基于邻接矩阵的深度优先搜索 ----------
void DFS(MGraph G, int i) {
    int j;
    visit(i);                                   //访问初始顶点 i
    visited[i] = TRUE;                          //对 i 做已访问标记
    for (j = 0; j < G.vexnum; j++) {            //检测 i 的所有邻接点
        if (visited[j] == FALSE && G.edge[i][j] == 1)
            DFS(G, j);                          //j 为 i 的尚未访问的邻接点，递归访问 j
    }
}

// ---------- 辅助函数：建立并打印教材图 6.11 的无向图 ----------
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

void PrintMGraph() {
    cout << "图 G 的邻接矩阵（顶点 a~h）：" << endl;
    cout << "    ";
    for (int j = 0; j < G.vexnum; j++) cout << G.vex[j] << " ";
    cout << endl;
    for (int i = 0; i < G.vexnum; i++) {
        cout << "  " << G.vex[i] << " ";
        for (int j = 0; j < G.vexnum; j++) cout << G.edge[i][j] << " ";
        cout << endl;
    }
}

int main() {
    BuildMGraph();
    PrintMGraph();
    for (int i = 0; i < G.vexnum; i++) visited[i] = FALSE;
    cout << "从顶点 a 出发调用 DFS(G, 0) 的遍历序列：";
    DFS(G, 0);
    cout << endl;
    return 0;
}
