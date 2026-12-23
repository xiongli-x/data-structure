// ============================================================
// 文件：6.2_习题08_MGraph_PrintKVertices.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.2.6 本节试题精选
//       二、综合应用题 第 08 题（2023 统考真题）；答案见 6.2.7（P213-P214）
// 题目：已知有向图 G 采用邻接矩阵存储，类型定义如下。将图中出度大于入度的顶点
//       称为 K 顶点。请设计算法 int printVertices(MGraph G)，对给定的任意非空
//       有向图 G，输出 G 中所有的 K 顶点，并返回 K 顶点的个数。要求：
//       1) 给出算法的基本设计思想；2) 根据设计思想，采用 C 或 C++ 语言描述
//       算法，关键之处给出注释。
// 算法思想：采用邻接矩阵表示有向图时，一行中 1 的个数为该行对应顶点的出度，
//           一列中 1 的个数为该列对应顶点的入度。使用一个初值为零的计数器记录
//           K 顶点的个数。对图 G 的每个顶点，根据邻接矩阵计算其出度 outdegree
//           和入度 indegree。若 outdegree-indegree>0，则输出该顶点且计数器加 1。
//           最后返回计数器的值。
// 时间复杂度：O(n^2)    空间复杂度：O(1)
// ============================================================
#include <cstdio>
#include <iostream>
using namespace std;

#define MAXV 10                     //顶点数目的最大值（已定义常量）

typedef struct {                    //图的类型定义
    int numVertices, numEdges;      //图的顶点数和有向边数
    char VerticesList[MAXV];        //顶点表，MAXV 为已定义常量
    int Edge[MAXV][MAXV];           //邻接矩阵
} MGraph;

int printVertices(MGraph G) {
    //采用邻接矩阵存储，输出 K 顶点，返回个数
    int indegree, outdegree, k, m, count = 0;
    for (k = 0; k < G.numVertices; k++) {
        indegree = outdegree = 0;
        for (m = 0; m < G.numVertices; m++)         //计算顶点的出度
            outdegree += G.Edge[k][m];
        for (m = 0; m < G.numVertices; m++)         //计算顶点的入度
            indegree += G.Edge[m][k];
        if (outdegree > indegree) {
            printf("%c", G.VerticesList[k]);
            count++;
        }
    }
    return count;                                   //返回 K 顶点的个数
}

// 辅助函数：初始化含 n 个顶点的空有向图 G
void InitGraph(MGraph &G, int n, const char *names) {
    G.numVertices = n;
    G.numEdges = 0;
    for (int i = 0; i < n; i++) {
        G.VerticesList[i] = names[i];
        for (int j = 0; j < n; j++)
            G.Edge[i][j] = 0;
    }
}

// 辅助函数：在有向图 G 中添加一条弧 <u, v>
void AddArc(MGraph &G, int u, int v) {
    G.Edge[u][v] = 1;
    G.numEdges++;
}

int main() {
    MGraph G;
    InitGraph(G, 4, "abcd");
    // 题图有向图的弧：a->b、a->d、b->d、b->c、c->d
    AddArc(G, 0, 1);    // a->b
    AddArc(G, 0, 3);    // a->d
    AddArc(G, 1, 3);    // b->d
    AddArc(G, 1, 2);    // b->c
    AddArc(G, 2, 3);    // c->d

    cout << "有向图 G 的邻接矩阵：" << endl;
    cout << "    a b c d" << endl;
    for (int i = 0; i < G.numVertices; i++) {
        cout << "  " << G.VerticesList[i] << " ";
        for (int j = 0; j < G.numVertices; j++)
            cout << G.Edge[i][j] << " ";
        cout << endl;
    }

    cout << "K 顶点：";
    int count = printVertices(G);
    cout << endl;
    cout << "K 顶点个数：" << count << endl;
    return 0;
}
