// ============================================================
// 文件：6.4.1_Prim_MST.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.4.1 最小生成树（P227）
// 内容：Prim（普里姆）算法构造最小生成树
// 伪代码：
//       void Prim(G,T){
//           T=∅;                    //初始化空树
//           U={w};                  //添加任意一个顶点w
//           while((V-U)!=∅){        //若树中不含全部顶点
//               设(u,v)是使u∈U与v∈(V-U)，且权值最小的边;
//               T=T∪{(u,v)};        //边归入树
//               U=U∪{v};            //顶点归入树
//           }
//       }
// 说明：用邻接矩阵 MGraph 存储带权连通无向图；每次从"已入树顶点集 U"向
//       "未入树顶点集 V-U"扩展一条权值最小的边，把该边的另一端点并入 U，
//       直到所有顶点都并入 U（共加入 |V|-1 条边）。
// 时间复杂度：O(|V|^2)（与边数无关，适合边稠密图）   空间复杂度：O(|V|)
// 注：教材 P227 该框为伪代码，此处按伪代码逐句补全成可编译 C++，算法不变。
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

void Prim(MGraph G, int w) {            // 教材参数为 (G,T)，w 为任取的初始顶点（下标从 0 开始）
    bool inU[MaxVertexNum];             // inU[i]=true 表示顶点 i 已并入集合 U
    int numU = 0;                       // U 中的顶点数
    int nT = 0;                         // T 中的边数
    int total = 0;                      // 生成树的总权值

    // T=∅;        //初始化空树
    // U={w};      //添加任意一个顶点 w
    for (int i = 0; i < G.vexnum; i++)
        inU[i] = false;
    inU[w] = true;
    numU = 1;
    cout << "  初始化：U={v" << G.Vex[w] << "}，T=∅" << endl;

    while (numU < G.vexnum) {           // while((V-U)!=∅)  若树中不含全部顶点
        // 设 (u,v) 是使 u∈U 与 v∈(V-U)，且权值最小的边
        int minW = INF, u = -1, v = -1;
        for (int i = 0; i < G.vexnum; i++) {
            if (!inU[i]) continue;                  // 只考察 u∈U
            for (int j = 0; j < G.vexnum; j++) {
                if (inU[j]) continue;               // 只考察 v∈(V-U)
                if (G.Edge[i][j] < minW) {
                    minW = G.Edge[i][j];
                    u = i;
                    v = j;
                }
            }
        }
        if (u == -1) {                  // (V-U) 中的顶点与 U 无边的极端情况：图不连通
            cout << "图不连通，无法构造生成树" << endl;
            return;
        }
        // T=T∪{(u,v)};     //边归入树
        nT++;
        total += minW;
        // U=U∪{v};         //顶点归入树
        inU[v] = true;
        numU++;
        cout << "  第 " << nT << " 次扩展：选边 (v" << G.Vex[u] << ",v" << G.Vex[v] << ")，权值 "
             << minW << "，并入顶点 v" << G.Vex[v] << endl;
    }
    cout << "最小生成树总权值 = " << total << endl;
}

// 教学示例：图 6.15 的带权无向连通图（6 个顶点 v1~v6，10 条边）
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

    cout << endl << "Prim(G,T)，从顶点 v1 出发：" << endl;
    Prim(G, 0);                         // w = 0 表示从顶点 v1 开始
    return 0;
}
