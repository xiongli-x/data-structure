// ============================================================
// 文件：6.4_习题07_Graph_DFSTopoSort.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.4.6 本节试题精选
//      二、综合应用题 第 07 题；答案见 6.4.7 答案与解析（P257）
// 题目：试编写利用 DFS 实现有向无环图拓扑排序的算法。
// 算法思想：在 DFS 的基础上加入 time 变量，顶点访问（递归返回、退栈）时记录
//           结束时间 finishTime[v] = time；将结束时间从大到小排序，即可得到
//           拓扑序列（有向无环图的逆后序）。
// 时间复杂度：O(n^2)（邻接矩阵存储；邻接表为 O(n+e)）   空间复杂度：O(n)
// 说明：教材答案用 Graph G（G.vexnum）与 FirstNeighbor/NextNeighbor 基本操作
//       描述算法，本文件以邻接矩阵实现这些基本操作，教材函数原样保留。
// 注：教材计时全局变量名为 time，与 C 标准库函数 time() 重名，故教材代码放入
//     namespace wangdao 中保持原名；time、finishTime 的初值由 DFSTraverse 设置。
// ============================================================
#include <iostream>
using namespace std;

#define MAX_VERTEX_NUM 100

#define FALSE false
#define TRUE true

typedef char VertexType;

typedef struct {
    VertexType vexs[MAX_VERTEX_NUM];                // 顶点表
    int Edge[MAX_VERTEX_NUM][MAX_VERTEX_NUM];       // 邻接矩阵，1 表示有弧
    int vexnum, arcnum;                             // 图的顶点数和弧数
} Graph;

// 注：教材的全局计时变量名 time 与 C 标准库函数 time() 重名，编译器报重复定义，
//     故把教材代码（含 visited、time、finishTime）整体放入 namespace wangdao，
//     变量名与语句保持原样。
namespace wangdao {

bool visited[MAX_VERTEX_NUM];       // 访问标记数组
int time;                           // 时间计数器（顶点结束时递增）
int finishTime[MAX_VERTEX_NUM];     // 各顶点的结束时间

// 访问顶点 v
void visit(Graph G, int v) {
    cout << G.vexs[v] << " ";
}

// 求顶点 v 的第一个邻接点，不存在返回 -1
int FirstNeighbor(Graph G, int v) {
    for (int w = 0; w < G.vexnum; w++)
        if (G.Edge[v][w] > 0)
            return w;
    return -1;
}

// 求顶点 v 在邻接点 w 之后的下一个邻接点，不存在返回 -1
int NextNeighbor(Graph G, int v, int w) {
    for (int j = w + 1; j < G.vexnum; j++)
        if (G.Edge[v][j] > 0)
            return j;
    return -1;
}

// ---------- 教材代码（P257） ----------
void DFS(Graph G,int v);        // 前置声明（DFS 定义在 DFSTraverse 之后）

void DFSTraverse(Graph G) {
    int v;
    for(v=0;v<G.vexnum;++v)
        visited[v]=FALSE;                       // 初始化访问标记数组
    time=0;
    for(v=0;v<G.vexnum;++v)                     // 本代码从 v=0 开始遍历
        if(!visited[v]) DFS(G,v);
}

void DFS(Graph G,int v) {
    int w;
    visited[v]=TRUE;
    visit(G,v);
    for(w=FirstNeighbor(G,v);w>=0;w=NextNeighbor(G,v,w))
        if(!visited[w]) {                       // w 为 v 的尚未访问的邻接点
            DFS(G,w);
        }
    time=time+1;finishTime[v]=time;
}

} // namespace wangdao

// ---------- 辅助函数 ----------
void InitGraph(Graph &G, int n) {
    G.vexnum = n;
    G.arcnum = 0;
    for (int i = 0; i < n; i++) {
        G.vexs[i] = char('0' + i);
        for (int j = 0; j < n; j++)
            G.Edge[i][j] = 0;
    }
}

void InsertArc(Graph &G, int u, int v) {
    G.Edge[u][v] = 1;
    G.arcnum++;
}

int main() {
    // 构造有向无环图：顶点 0~5，弧 0→1, 0→2, 1→3, 2→3, 2→4, 3→5, 4→5
    Graph G;
    InitGraph(G, 6);
    int arcs[][2] = { {0, 1}, {0, 2}, {1, 3}, {2, 3}, {2, 4}, {3, 5}, {4, 5} };
    for (int k = 0; k < 7; k++)
        InsertArc(G, arcs[k][0], arcs[k][1]);

    cout << "有向无环图 G 的弧：";
    for (int k = 0; k < 7; k++)
        cout << G.vexs[arcs[k][0]] << "->" << G.vexs[arcs[k][1]] << " ";
    cout << endl;

    cout << "DFS 访问次序：";
    wangdao::DFSTraverse(G);
    cout << endl;

    cout << "各顶点的结束时间 finishTime：" << endl;
    for (int v = 0; v < G.vexnum; v++)
        cout << "  顶点 " << G.vexs[v] << " : " << wangdao::finishTime[v] << endl;

    // 将结束时间从大到小排序，即可得到拓扑序列
    int order[MAX_VERTEX_NUM];
    for (int v = 0; v < G.vexnum; v++)
        order[v] = v;
    for (int i = 0; i < G.vexnum - 1; i++) {
        int maxPos = i;
        for (int j = i + 1; j < G.vexnum; j++)
            if (wangdao::finishTime[order[j]] > wangdao::finishTime[order[maxPos]])
                maxPos = j;
        int tmp = order[i];
        order[i] = order[maxPos];
        order[maxPos] = tmp;
    }

    cout << "按结束时间从大到小排序得到的拓扑序列：";
    for (int i = 0; i < G.vexnum; i++)
        cout << G.vexs[order[i]] << " ";
    cout << endl;
    return 0;
}
