// ============================================================
// 文件：6.4.2_Dijkstra_ShortestPath.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.4.2 最短路径（P229-P230）
// 内容：Dijkstra（迪杰斯特拉）算法求带权图的单源最短路径
// 算法描述（教材 P229 文字步骤，无代码框，此处按步骤逐条实现）：
//   三个辅助数组：
//     final[]：标记各顶点是否已找到最短路径（是否属于集合 S）
//     dist[] ：记录从源点到各顶点的当前最短路径长度，无直接边则为 ∞
//     path[] ：记录从源点到顶点 i 的最短路径的前驱（教材"暂不考虑对 path[] 的操作"，
//              本文件补出 path[] 的维护，用于回溯输出完整最短路径）
//   步骤（设源点为顶点 0，S 初始仅含顶点 0，图用邻接矩阵 arcs 表示）：
//     1) 初始化：集合 S={0}，dist[i]=arcs[0][i]，i=1,2,…,n-1
//     2) 选择最短路径顶点：在 V-S 中选出 dist 最小的顶点 j，将其加入 S
//     3) 松弛操作：对从 j 出发的邻接顶点 k（arcs[j][k]≠∞），若
//        dist[j]+arcs[j][k]<dist[k]，则更新 dist[k]
//     4) 重复步骤 2)~3) 共 n-1 次，直至所有顶点都包含在 S 中
// 时间复杂度：O(|V|^2)      空间复杂度：O(|V|)
// 注：教材 P229-P230 只给出文字步骤与表 6.2 的执行过程（无代码框），此文件按步骤
//     实现，并补充 path[] 的维护；Dijkstra 算法不适用于带负权边的图。
// ============================================================
#include <iostream>
using namespace std;

typedef int VertexType;
typedef int EdgeType;

#define MaxVertexNum 100
#define INF 0x3f3f3f3f          // 表示 ∞（两倍 INF 仍在 int 范围内，避免加法溢出）

typedef struct {
    VertexType Vex[MaxVertexNum];                  // 顶点表（存放顶点编号 1~n）
    EdgeType Edge[MaxVertexNum][MaxVertexNum];     // 邻接矩阵，arcs[i][j]：有向边 <i,j> 的权值
    int vexnum, arcnum;                            // 图的当前顶点数和边数
} MGraph;

void PrintState(MGraph G, bool final[], int dist[], int path[]);   // 辅助函数，定义见后

void Dijkstra(MGraph G, int v0, bool final[], int dist[], int path[]) {
    int n = G.vexnum;
    // 1) 初始化：集合 S={v0}，dist[i]=arcs[v0][i]
    for (int i = 0; i < n; i++) {
        final[i] = false;                                        // 标记各顶点是否已找到最短路径
        dist[i] = G.Edge[v0][i];                                 // 从源点到 i 的当前最短路径长度
        path[i] = (i != v0 && G.Edge[v0][i] < INF) ? v0 : -1;    // 最短路径上 i 的前驱
    }
    final[v0] = true;                                            // 将源点（顶点 0）放入 S
    cout << "初始化：";
    PrintState(G, final, dist, path);

    // 4) 重复步骤 2)~3) 共 n-1 次，直至所有顶点都包含在集合 S 中
    for (int round = 1; round < n; round++) {
        // 2) 选择最短路径顶点：在 V-S 中选出 dist 最小的顶点 j，将其加入集合 S
        int j = -1, minDist = INF;
        for (int i = 0; i < n; i++)
            if (!final[i] && dist[i] < minDist) {
                minDist = dist[i];
                j = i;
            }
        if (j == -1) {                                           // V-S 中剩余顶点均不可达
            cout << "第 " << round << " 轮：剩余顶点不可达，算法结束" << endl;
            break;
        }
        final[j] = true;                                         // 顶点 j 加入集合 S

        // 3) 松弛操作：对从顶点 j 出发的每个邻接顶点 k
        for (int k = 0; k < n; k++) {
            if (G.Edge[j][k] < INF && dist[j] + G.Edge[j][k] < dist[k]) {
                dist[k] = dist[j] + G.Edge[j][k];                // 更新 dist[k]
                path[k] = j;                                     // 更新前驱（用于回溯最短路径）
            }
        }
        cout << "第 " << round << " 轮（加入 v" << G.Vex[j] << "）：";
        PrintState(G, final, dist, path);
    }
}

// ---------------- 辅助函数 ----------------
void PrintState(MGraph G, bool final[], int dist[], int path[]) {
    cout << "S={";
    for (int i = 0; i < G.vexnum; i++)
        if (final[i]) cout << "v" << G.Vex[i] << " ";
    cout << "}；dist = ";
    for (int i = 0; i < G.vexnum; i++) {
        if (dist[i] >= INF) cout << "∞ ";
        else cout << dist[i] << " ";
    }
    cout << "；path = ";
    for (int i = 0; i < G.vexnum; i++) {
        if (path[i] == -1) cout << "- ";
        else cout << "v" << G.Vex[path[i]] << " ";
    }
    cout << endl;
}

void PrintOnePath(MGraph G, int v, int path[]) {        // 由 path[] 回溯输出源点到 v 的最短路径
    if (path[v] == -1) {
        cout << "v" << G.Vex[v];
        return;
    }
    PrintOnePath(G, path[v], path);
    cout << "→v" << G.Vex[v];
}

// 教学示例：图 6.17 的带权有向图（5 个顶点 v1~v5，10 条有向边，源点为 v1）
void CreateGraph(MGraph &G) {
    int n = 5;
    G.vexnum = n;
    G.arcnum = 0;
    for (int i = 0; i < n; i++)
        G.Vex[i] = i + 1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            G.Edge[i][j] = (i == j) ? 0 : INF;
    int arcs[10][3] = {                 // {起点序号, 终点序号, 权值}，顶点序号从 1 开始
        {1, 2, 10}, {1, 5, 5}, {2, 3, 1}, {2, 5, 2}, {3, 4, 4},
        {4, 1, 7}, {4, 3, 6}, {5, 2, 3}, {5, 3, 9}, {5, 4, 2}
    };
    for (int k = 0; k < 10; k++) {
        int u = arcs[k][0] - 1, v = arcs[k][1] - 1, w = arcs[k][2];
        G.Edge[u][v] = w;               // 有向边 <u,v>
        G.arcnum++;
    }
}

void PrintGraph(MGraph G) {
    cout << "带权有向图 G（5 个顶点 v1~v5，10 条有向边）：" << endl;
    for (int i = 0; i < G.vexnum; i++)
        for (int j = 0; j < G.vexnum; j++)
            if (i != j && G.Edge[i][j] < INF)
                cout << "  <v" << G.Vex[i] << ",v" << G.Vex[j] << "> 权值 " << G.Edge[i][j] << endl;
}

int main() {
    MGraph G;
    CreateGraph(G);
    PrintGraph(G);

    bool final[MaxVertexNum];
    int dist[MaxVertexNum];
    int path[MaxVertexNum];

    cout << endl << "Dijkstra(G, v1) 执行过程（源点为 v1）：" << endl;
    Dijkstra(G, 0, final, dist, path);

    cout << endl << "从 v1 到各顶点的最短路径：" << endl;
    for (int i = 1; i < G.vexnum; i++) {
        cout << "  v1 到 v" << G.Vex[i] << "：最短路径长度 " << dist[i] << "，路径 ";
        PrintOnePath(G, i, path);
        cout << endl;
    }
    return 0;
}
