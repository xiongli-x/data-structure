// ============================================================
// 文件：6.4.1_Kruskal_MST.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.4.1 最小生成树（P228）
// 内容：Kruskal（克鲁斯卡尔）算法构造最小生成树
// 伪代码：
//       void Kruskal(V,T){
//           T=V;                    //初始化树T，仅含顶点
//           numS=n;                 //连通分量数
//           while(numS>1){          //若连通分量数大于1
//               从E中取出权值最小的边(v,u);
//               if(v和u属于T中不同的连通分量){
//                   T=T∪{(v,u)};    //将此边加入生成树中
//                   numS--;         //连通分量数减1
//               }
//           }
//       }
// 说明：把图中所有边按权值递增排序后依次考察；用并查集判断边的两端点是否属于
//       T 中不同的连通分量，若是则把该边并入 T，连通分量数减 1，直到 numS=1。
// 时间复杂度：O(|E|log|E|)（主要开销在边排序，适合边稀疏图）   空间复杂度：O(|V|+E)
// 注：教材 P228 该框为伪代码，此处按伪代码逐句补全成可编译 C++，算法不变。
// ============================================================
#include <iostream>
using namespace std;

typedef int VertexType;
typedef int EdgeType;

#define MaxVertexNum 100
#define MaxEdgeNum 100
#define INF 0x3f3f3f3f          // 表示无穷大（两倍 INF 仍在 int 范围内，避免溢出）

typedef struct {
    VertexType Vex[MaxVertexNum];                  // 顶点表（存放顶点编号 1~n）
    EdgeType Edge[MaxVertexNum][MaxVertexNum];     // 邻接矩阵，边表
    int vexnum, arcnum;                            // 图的当前顶点数和边数
} MGraph;

typedef struct {
    int u, v;                                      // 边的两个端点（下标从 0 开始）
    int w;                                         // 边的权值
} Edge;                                            // 边集 E 中的元素

int FindRoot(int parent[], int x);                  // 并查集查找根（辅助函数，定义见后）
void UnionRoot(int parent[], int a, int b);         // 并查集合并（辅助函数，定义见后）

void Kruskal(MGraph G) {
    Edge E[MaxEdgeNum];                 // 边集 E
    int eNum = 0;
    for (int i = 0; i < G.vexnum; i++)  // 从图中取出全部边放入 E
        for (int j = i + 1; j < G.vexnum; j++)
            if (G.Edge[i][j] < INF) {
                E[eNum].u = i;
                E[eNum].v = j;
                E[eNum].w = G.Edge[i][j];
                eNum++;
            }
    // 将 E 中边按权值递增排序，便于"从 E 中取出权值最小的边"
    for (int i = 0; i < eNum - 1; i++)
        for (int j = eNum - 1; j > i; j--)
            if (E[j].w < E[j - 1].w) {
                Edge t = E[j];
                E[j] = E[j - 1];
                E[j - 1] = t;
            }

    // T=V;         //初始化树 T，仅含顶点（T 中初始没有边）
    int parent[MaxVertexNum];           // 并查集：每个顶点自成一个连通分量
    for (int i = 0; i < G.vexnum; i++)
        parent[i] = i;
    int numS = G.vexnum;                // 连通分量数
    int nT = 0;                         // T 中的边数
    int total = 0;                      // 生成树的总权值
    int idx = 0;                        // 当前考察到 E 中的第 idx 条边

    while (numS > 1) {                  // 若连通分量数大于 1
        if (idx >= eNum) break;         // 边已考察完（图不连通）
        Edge e = E[idx++];              // 从 E 中取出权值最小的边 (v,u)
        // if (v 和 u 属于 T 中不同的连通分量)
        if (FindRoot(parent, e.v) != FindRoot(parent, e.u)) {
            // T=T∪{(v,u)};             //将此边加入生成树中
            UnionRoot(parent, e.v, e.u);
            nT++;
            total += e.w;
            cout << "  第 " << nT << " 条边：(v" << G.Vex[e.u] << ",v" << G.Vex[e.v]
                 << ")，权值 " << e.w << endl;
            numS--;                     // 连通分量数减 1
        } else {
            cout << "  舍弃边 (v" << G.Vex[e.u] << ",v" << G.Vex[e.v] << ")，权值 " << e.w
                 << "（两端点已在同一连通分量，会形成回路）" << endl;
        }
    }
    if (numS == 1)
        cout << "最小生成树总权值 = " << total << endl;
    else
        cout << "图不连通，无法构造生成树" << endl;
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

// 教学示例：图 6.16 的带权无向连通图（6 个顶点 v1~v6，10 条边）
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

    cout << endl << "Kruskal(V,T) 执行过程：" << endl;
    Kruskal(G);
    return 0;
}
