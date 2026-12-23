// ============================================================
// 文件：6.4.2_Floyd_ShortestPath.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.4.2 最短路径（P230-P231）
// 内容：Floyd（弗洛伊德）算法求各顶点之间最短路径
// 算法描述（教材 P230-P231 公式与文字，无代码框，此处按公式实现）：
//   迭代产生 n 阶方阵序列 A^(-1), A^(0), …, A^(n-1)，其中
//     A^(-1)[i][j] = arcs[i][j]
//     A^(k)[i][j]  = Min{ A^(k-1)[i][j], A^(k-1)[i][k] + A^(k-1)[k][j] }, k=0,1,…,n-1
//   A^(k)[i][j] 表示从 vi 到 vj、中间顶点编号不超过 k 的最短路径长度；
//   A^(n-1)[i][j] 即为 vi 到 vj 的最短路径长度。每次迭代以 vk 为中间顶点，
//   更新所有顶点对 (i,j) 的距离；代码结构紧凑，仅需一个三重循环。
// 时间复杂度：O(|V|^3)      空间复杂度：O(|V|^2)
// 注：教材 P231 只给出递推公式与表 6.3 的执行过程（无代码框），此文件按公式实现；
//     Floyd 算法允许图中存在负权边，但不允许存在负权环。
// ============================================================
#include <iostream>
using namespace std;

typedef int VertexType;
typedef int EdgeType;

#define MaxVertexNum 100
#define INF 0x3f3f3f3f          // 表示 ∞（两倍 INF 仍在 int 范围内，避免加法溢出）

typedef struct {
    VertexType Vex[MaxVertexNum];                  // 顶点表（存放顶点编号）
    EdgeType Edge[MaxVertexNum][MaxVertexNum];     // 邻接矩阵，arcs[i][j]：有向边 <i,j> 的权值
    int vexnum, arcnum;                            // 图的当前顶点数和边数
} MGraph;

void PrintMatrix(const char *name, int A[][MaxVertexNum], MGraph G);  // 辅助函数，定义见后

void Floyd(MGraph G, int A[][MaxVertexNum]) {
    int n = G.vexnum;
    // 初始化：方阵 A^(-1)[i][j] = arcs[i][j]
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            A[i][j] = G.Edge[i][j];
    PrintMatrix("A^(-1)", A, G);

    // 依次考虑顶点 k 作为中间顶点（k = 0,1,…,n-1），每次迭代得到一个方阵 A^(k)
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                // A^(k)[i][j] = Min{ A^(k-1)[i][j], A^(k-1)[i][k] + A^(k-1)[k][j] }
                if (A[i][k] + A[k][j] < A[i][j])
                    A[i][j] = A[i][k] + A[k][j];
            }
        }
        // 输出本轮得到的方阵 A^(k)
        char name[16];
        name[0] = 'A'; name[1] = '^'; name[2] = '(';
        name[3] = char('0' + k); name[4] = ')'; name[5] = '\0';
        PrintMatrix(name, A, G);
    }
}

// ---------------- 辅助函数 ----------------
void PrintMatrix(const char *name, int A[][MaxVertexNum], MGraph G) {
    cout << "方阵 " << name << "（从 vi 到 vj 的最短路径长度）：" << endl;
    cout << "        ";
    for (int j = 0; j < G.vexnum; j++) cout << "v" << G.Vex[j] << "      ";
    cout << endl;
    for (int i = 0; i < G.vexnum; i++) {
        cout << "  v" << G.Vex[i] << "   ";
        for (int j = 0; j < G.vexnum; j++) {
            if (A[i][j] >= INF) cout << "∞      ";
            else cout << A[i][j] << "      ";
        }
        cout << endl;
    }
    cout << endl;
}

// 教学示例：图 6.19 的带权有向图（3 个顶点 v0~v2 及邻接矩阵
//   [ 0   6  13 ]
//   [ 10  0   4 ]
//   [ 5  ∞   0 ] ）
void CreateGraph(MGraph &G) {
    int n = 3;
    G.vexnum = n;
    G.arcnum = 0;
    for (int i = 0; i < n; i++)
        G.Vex[i] = i;                            // 顶点编号 v0, v1, v2
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            G.Edge[i][j] = (i == j) ? 0 : INF;
    int arcs[5][3] = {                           // {起点, 终点, 权值}
        {0, 1, 6}, {0, 2, 13}, {1, 0, 10}, {1, 2, 4}, {2, 0, 5}
    };
    for (int k = 0; k < 5; k++) {
        int u = arcs[k][0], v = arcs[k][1], w = arcs[k][2];
        G.Edge[u][v] = w;                        // 有向边 <u,v>
        G.arcnum++;
    }
}

int main() {
    MGraph G;
    CreateGraph(G);

    int A[MaxVertexNum][MaxVertexNum];
    cout << "Floyd(G, A) 执行过程（依次以 v0、v1、v2 为中间顶点）：" << endl << endl;
    Floyd(G, A);

    cout << "最终各顶点对之间的最短路径长度：" << endl;
    for (int i = 0; i < G.vexnum; i++) {
        for (int j = 0; j < G.vexnum; j++) {
            if (i == j) continue;
            cout << "  v" << G.Vex[i] << " 到 v" << G.Vex[j] << "：";
            if (A[i][j] >= INF) cout << "不可达" << endl;
            else cout << A[i][j] << endl;
        }
    }
    return 0;
}
