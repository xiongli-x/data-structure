// ============================================================
// 文件：6.4.1_MST_Generic.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.4.1 最小生成树（P226）
// 内容：通用的最小生成树算法框架 GENERIC_MST（教材伪代码 → 可运行 C++）
// 伪代码：
//       GENERIC_MST(G){
//           T=NULL;
//           while T 未形成一棵生成树;
//               do 找到一条最小代价边(u,v)并且加入T后不会产生回路;
//                   T=T∪(u,v);
//       }
// 说明：用邻接矩阵 MGraph 存储带权连通无向图；T 为生成树的边集（初始 T=NULL）；
//       用并查集判断加入边 (u,v) 后是否会产生回路；每轮在所有"加入后不产生回路"
//       的边中选出权值最小的一条加入 T，直到 T 含 |V|-1 条边（形成一棵生成树）。
// 时间复杂度：O(|V|·|E|)（共选 |V|-1 条边，每轮扫描全部边）   空间复杂度：O(|V|+E)
// 注：教材 P226 该框为伪代码，此处按伪代码逐句补全成可编译 C++，算法不变。
// ============================================================
#include <iostream>
using namespace std;

typedef int VertexType;
typedef int EdgeType;

#define MaxVertexNum 100
#define INF 0x3f3f3f3f          // 表示无穷大（两倍 INF 仍在 int 范围内，避免溢出）

typedef struct {
    VertexType Vex[MaxVertexNum];                  // 顶点表（存放顶点编号 1~n）
    EdgeType Edge[MaxVertexNum][MaxVertexNum];     // 邻接矩阵，边表
    int vexnum, arcnum;                            // 图的当前顶点数和边数
} MGraph;

int FindRoot(int parent[], int x);                  // 并查集查找根（辅助函数，定义见后）
void UnionRoot(int parent[], int a, int b);         // 并查集合并（辅助函数，定义见后）

void GENERIC_MST(MGraph G) {
    int nT = 0;                         // T 中的边数（T=NULL 表示初始不含任何边）
    int total = 0;                      // 生成树的总权值
    int parent[MaxVertexNum];           // 并查集，用于判断"加入 T 后不会产生回路"
    for (int i = 0; i < G.vexnum; i++)
        parent[i] = i;
    while (nT < G.vexnum - 1) {         // while T 未形成一棵生成树（n 个顶点需 n-1 条边）
        int bestU = -1, bestV = -1, bestW = INF;
        // 找到一条最小代价边 (u,v) 并且加入 T 后不会产生回路
        for (int u = 0; u < G.vexnum; u++) {
            for (int v = u + 1; v < G.vexnum; v++) {
                if (G.Edge[u][v] < bestW && FindRoot(parent, u) != FindRoot(parent, v)) {
                    bestW = G.Edge[u][v];
                    bestU = u;
                    bestV = v;
                }
            }
        }
        if (bestU == -1) break;         // 找不到这样的边，说明图不连通
        // T = T ∪ (u,v)
        UnionRoot(parent, bestU, bestV);
        nT++;
        total += bestW;
        cout << "  第 " << nT << " 条边：(v" << G.Vex[bestU] << ",v" << G.Vex[bestV]
             << ")，权值 " << bestW << endl;
    }
    if (nT == G.vexnum - 1)
        cout << "T 已形成一棵生成树，总权值 = " << total << endl;
    else
        cout << "图不连通，T 未形成生成树" << endl;
}

// ---------------- 辅助函数 ----------------
int FindRoot(int parent[], int x) {     // 并查集：带路径压缩地查找 x 所在连通分量的根
    if (parent[x] == x)
        return x;
    return parent[x] = FindRoot(parent, parent[x]);
}

void UnionRoot(int parent[], int a, int b) {    // 并查集：把 a、b 所在的两个连通分量合并
    int ra = FindRoot(parent, a);
    int rb = FindRoot(parent, b);
    if (ra != rb)
        parent[ra] = rb;
}

// 教学示例：图 6.15 / 图 6.16 的带权无向连通图（6 个顶点 v1~v6，10 条边）
void CreateGraph(MGraph &G) {
    int n = 6;
    G.vexnum = n;
    G.arcnum = 0;
    for (int i = 0; i < n; i++)
        G.Vex[i] = i + 1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            G.Edge[i][j] = (i == j) ? 0 : INF;
    int arcs[10][3] = {                 // {起点序号, 终点序号, 权值}，顶点序号从 1 开始
        {1, 2, 6}, {1, 3, 1}, {1, 4, 5}, {2, 3, 5}, {2, 5, 3},
        {3, 4, 5}, {3, 5, 6}, {3, 6, 4}, {4, 6, 2}, {5, 6, 6}
    };
    for (int k = 0; k < 10; k++) {
        int u = arcs[k][0] - 1, v = arcs[k][1] - 1, w = arcs[k][2];
        G.Edge[u][v] = G.Edge[v][u] = w;
        G.arcnum++;
    }
}

void PrintGraph(MGraph G) {
    cout << "带权无向图 G（6 个顶点 v1~v6，10 条边）：" << endl;
    for (int i = 0; i < G.vexnum; i++) {
        for (int j = i + 1; j < G.vexnum; j++) {
            if (G.Edge[i][j] < INF)
                cout << "  (v" << G.Vex[i] << ",v" << G.Vex[j] << ") 权值 " << G.Edge[i][j] << endl;
        }
    }
}

int main() {
    MGraph G;
    CreateGraph(G);
    PrintGraph(G);

    cout << endl << "GENERIC_MST 执行过程：" << endl;
    GENERIC_MST(G);
    return 0;
}
