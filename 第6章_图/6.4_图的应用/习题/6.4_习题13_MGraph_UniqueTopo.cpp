// ============================================================
// 文件：6.4_习题13_MGraph_UniqueTopo.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.4.6 本节试题精选
//      二、综合应用题 第 13 题；答案见 6.4.7 答案与解析（P260-P261）
// 题目：[2024 统考真题] 已知有向图 G 采用邻接矩阵存储，类型定义如下：
//       typedef struct { int numVertices, numEdges; char VerticesList[MAXV];
//                        int Edge[MAXV][MAXV]; } MGraph;
//       请设计算法：int uniquely(MGraph G)，判定 G 是否存在唯一的拓扑序列，
//       若是则返回 1，否则返回 0。要求给出算法基本设计思想并用 C 或 C++ 描述。
// 算法思想：建立图 G 各顶点的入度表 degree[]。选择入度为 0 的顶点 v，将 v 的
//           所有邻接点的入度减 1，重复执行这个过程。若每次选中的入度为 0 的
//           顶点有且仅有一个，且共进行了 G.numVertices 次，则意味着存在唯一的
//           拓扑序列，返回 1，否则不存在拓扑序列，或者存在多个拓扑序列，返回 0。
// 时间复杂度：O(n^2)    空间复杂度：O(n)（入度表 degree[]）
// 注：教材 P260 题干函数原型印作 "int uniquely(MGraqh G)"，应为 "MGraph G"。
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

#define MAXV 10

typedef struct                      // 图的类型定义
{
    int numVertices, numEdges;      // 图的顶点数和有向边数
    char VerticesList[MAXV];        // 顶点表，MAXV 为已定义常量
    int Edge[MAXV][MAXV];           // 邻接矩阵
} MGraph;

// ---------- 教材代码（P260-P261） ----------
int uniquely(MGraph G) // 判定有向图是否存在唯一的拓扑序列
{
    int *degree,i,j,count=0,in0=-1,prev_in0;
    degree=(int*)malloc(G.numVertices*sizeof(int));
    for(j=0;j<G.numVertices;j++) { // 计算各顶点的入度
        degree[j]=0;
        for(i=0;i<G.numVertices;i++)
            degree[j]+=G.Edge[i][j];
        if(degree[j]==0) {
            if(in0==-1) in0=j;      // 入度为0的顶点
            else in0=-2;            // 有多个入度为0的顶点
        }
    }
    while(in0>=0) {
        count++;
        prev_in0=in0;
        in0=-1;
        for(j=0;j<G.numVertices;j++)
            if(G.Edge[prev_in0][j]>0) {
                if(--degree[j]==0) {    // 邻接点入度值减 1
                    if(in0==-1) in0=j;  // 入度为0的顶点
                    else in0=-2;        // 有多个入度为0的顶点
                }
            }
    }
    free(degree);
    if(count==G.numVertices) return 1;
    else return 0;
}

// ---------- 辅助函数 ----------
void InitMGraph(MGraph &G, int n, int m) {
    G.numVertices = n;
    G.numEdges = m;
    for (int i = 0; i < n; i++) {
        G.VerticesList[i] = char('A' + i);
        for (int j = 0; j < n; j++)
            G.Edge[i][j] = 0;
    }
}

void AddEdge(MGraph &G, int u, int v) {
    G.Edge[u][v] = 1;
}

void PrintCase(const char *name, MGraph &G, int arcs[][2], int m) {
    cout << "【" << name << "】顶点数 " << G.numVertices << "，弧：";
    for (int k = 0; k < m; k++)
        cout << G.VerticesList[arcs[k][0]] << "->" << G.VerticesList[arcs[k][1]] << " ";
    cout << endl;
    int res = uniquely(G);
    cout << "  uniquely(G) = " << res
         << (res ? "（存在唯一拓扑序列）" : "（不存在唯一拓扑序列）") << endl;
}

int main() {
    // 情形 1：链状 0→1→2→3，每一步只有一个入度为 0 的顶点，拓扑序列唯一
    {
        MGraph G;
        InitMGraph(G, 4, 3);
        int arcs[][2] = { {0, 1}, {1, 2}, {2, 3} };
        for (int k = 0; k < 3; k++) AddEdge(G, arcs[k][0], arcs[k][1]);
        PrintCase("拓扑序列唯一", G, arcs, 3);
    }
    // 情形 2：0 和 1 同时入度为 0，拓扑序列不唯一
    {
        MGraph G;
        InitMGraph(G, 3, 2);
        int arcs[][2] = { {0, 2}, {1, 2} };
        for (int k = 0; k < 2; k++) AddEdge(G, arcs[k][0], arcs[k][1]);
        PrintCase("存在多个入度为0的顶点", G, arcs, 2);
    }
    // 情形 3：0→1→2→0 构成回路，不存在拓扑序列
    {
        MGraph G;
        InitMGraph(G, 3, 3);
        int arcs[][2] = { {0, 1}, {1, 2}, {2, 0} };
        for (int k = 0; k < 3; k++) AddEdge(G, arcs[k][0], arcs[k][1]);
        PrintCase("图中存在回路", G, arcs, 3);
    }
    // 情形 4：0→1, 0→2, 1→3, 2→4, 3→5, 4→5，删除 0 后 1、2 同时入度为 0
    {
        MGraph G;
        InitMGraph(G, 6, 6);
        int arcs[][2] = { {0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 5}, {4, 5} };
        for (int k = 0; k < 6; k++) AddEdge(G, arcs[k][0], arcs[k][1]);
        PrintCase("后续步骤出现多个入度为0的顶点", G, arcs, 6);
    }
    return 0;
}
