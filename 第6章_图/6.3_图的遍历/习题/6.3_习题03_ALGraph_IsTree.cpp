// ============================================================
// 文件：6.3_习题03_ALGraph_IsTree.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.3.4 本节试题精选
//       二、综合应用题 第 03 题；答案见 6.3.5 答案与解析（P224）
// 题目：试设计一个算法，判断一个无向图 G 是否为一棵树。若是一棵树，则算法返回 true，
//       否则返回 false。
// 算法思想：一个无向图 G 是一棵树的充要条件是 G 是无回路的连通图（等价于 n 个顶点、n-1 条边的
//           连通图）。这里以遍历过程中统计的顶点数和边数作为判断条件：从顶点 1 出发做一次深度
//           优先遍历，若无向边在邻接表中出现两次，则一次遍历访问到 n 个顶点且累计边数 Enum 为
//           2(n-1) 时，可断定此图是一棵树。
// 时间复杂度：O(|V|+|E|)    空间复杂度：O(|V|)（visited 数组 + 递归工作栈）
// 注：① 教材答案中 visited 数组未在本段给出声明（视为全局数组），此处补
//        int visited[MAXSIZE];
//     ② 教材伪代码中局部变量 i 未声明，isTree 内已补 int i;
//     ③ 教材中用抽象图类型 Graph 与 FirstNeighbor/NextNeighbor 描述，本例以邻接表 ALGraph
//        实现（typedef ALGraph Graph），并在其存储结构上实现这两个基本操作。
// ============================================================
#include <iostream>
using namespace std;

#define TRUE 1
#define FALSE 0
#define MaxVertexNum 100            //图中顶点数目的最大值
#define MAXSIZE 100                 //访问标记数组最大长度

// ---------- 6.2.2 邻接表存储结构（ALGraph） ----------
typedef char VertexType;            //顶点数据类型
typedef struct ArcNode {            //边表结点
    int adjvex;                     //该弧所指向的顶点的位置
    struct ArcNode *nextarc;        //指向下一条弧的指针
    //InfoType info;                //网的边权值
} ArcNode;
typedef struct VNode {              //顶点表结点
    VertexType data;                //顶点信息
    ArcNode *firstarc;              //指向第一条依附该顶点的弧的指针
} VNode, AdjList[MaxVertexNum];
typedef struct {
    AdjList vertices;               //邻接表
    int vexnum, arcnum;             //图的顶点数和弧数
} ALGraph;                          //ALGraph 是以邻接表存储的图类型

typedef ALGraph Graph;              //本例以邻接表作为图类型 Graph 的实现

ALGraph G;
int visited[MAXSIZE];               //访问标记数组

// ---------- 图的两个基本操作（在邻接表存储结构上实现，顶点编号 1~n） ----------
int FirstNeighbor(Graph &G, int v) {            //求 v 的第一个邻接顶点，不存在返回 -1
    if (G.vertices[v].firstarc == NULL) return -1;
    return G.vertices[v].firstarc->adjvex;
}

int NextNeighbor(Graph &G, int v, int w) {      //求 v 的邻接顶点中 w 之后的下一个，不存在返回 -1
    ArcNode *p = G.vertices[v].firstarc;
    while (p != NULL) {
        if (p->adjvex == w)
            return p->nextarc ? p->nextarc->adjvex : -1;
        p = p->nextarc;
    }
    return -1;
}

void DFS(Graph &G, int v, int &Vnum, int &Enum, int visited[]);
// 教材中 isTree 在 DFS 之前给出，此处补充 DFS 的函数声明以便编译

bool isTree(Graph &G) {
    int i;
    for (i = 1; i <= G.vexnum; i++)
        visited[i] = FALSE;                     //访问标记 visited[] 初始化
    int Vnum = 0, Enum = 0;                     //记录顶点数和边数
    DFS(G, 1, Vnum, Enum, visited);
    if (Vnum == G.vexnum && Enum == 2 * (G.vexnum - 1))
        return true;                            //符合树的条件
    else
        return false;                           //不符合树的条件
}

void DFS(Graph &G, int v, int &Vnum, int &Enum, int visited[]) {
    //深度优先遍历图 G，统计访问过的顶点数和边数，通过 Vnum 和 Enum 返回
    visited[v] = TRUE; Vnum++;                  //作访问标记，顶点计数
    int w = FirstNeighbor(G, v);                //取 v 的第一个邻接顶点
    while (w != -1) {                           //当邻接顶点存在
        Enum++;                                 //边存在，边计数
        if (!visited[w])                        //当该邻接顶点未访问过
            DFS(G, w, Vnum, Enum, visited);
        w = NextNeighbor(G, v, w);
    }
}

// ---------- 辅助函数：建立 / 清空邻接表 ----------
void InsertArc(int u, int v) {                  //在 u 的邻接表尾部插入邻接点 v
    ArcNode *s = new ArcNode;
    s->adjvex = v;
    s->nextarc = NULL;
    if (G.vertices[u].firstarc == NULL) {
        G.vertices[u].firstarc = s;
    } else {
        ArcNode *p = G.vertices[u].firstarc;
        while (p->nextarc) p = p->nextarc;
        p->nextarc = s;
    }
}

void ClearGraph() {
    for (int i = 0; i < MaxVertexNum; i++) {
        ArcNode *p = G.vertices[i].firstarc;
        while (p) {
            ArcNode *q = p->nextarc;
            delete p;
            p = q;
        }
        G.vertices[i].firstarc = NULL;
    }
}

void BuildGraph(int n, const int edges[][2], int m) {   //无向图：顶点 1~n，edges 中为 m 条边
    ClearGraph();
    G.vexnum = n; G.arcnum = m;
    for (int i = 1; i <= n; i++) {
        G.vertices[i].data = (char)('0' + i);   //顶点信息：字符 '1'~'9'
        G.vertices[i].firstarc = NULL;
    }
    for (int k = 0; k < m; k++) {
        InsertArc(edges[k][0], edges[k][1]);
        InsertArc(edges[k][1], edges[k][0]);
    }
}

void PrintGraph(int n) {
    for (int i = 1; i <= n; i++) {
        cout << "  " << G.vertices[i].data << " -> ";
        for (ArcNode *p = G.vertices[i].firstarc; p; p = p->nextarc)
            cout << G.vertices[p->adjvex].data << " ";
        cout << endl;
    }
}

int main() {
    // 测试 1：4 个顶点、3 条边的连通无回路图（树）
    int e1[][2] = {{1, 2}, {1, 3}, {1, 4}};
    BuildGraph(4, e1, 3);
    cout << "测试 1：无向图（4 个顶点，3 条边）" << endl;
    PrintGraph(4);
    cout << "  isTree(G) = " << (isTree(G) ? "true" : "false") << "（期望 true）" << endl;

    // 测试 2：3 个顶点的无向完全图，有回路
    int e2[][2] = {{1, 2}, {2, 3}, {3, 1}};
    BuildGraph(3, e2, 3);
    cout << "测试 2：无向图（3 个顶点，3 条边，有回路）" << endl;
    PrintGraph(3);
    cout << "  isTree(G) = " << (isTree(G) ? "true" : "false") << "（期望 false）" << endl;

    // 测试 3：3 个顶点、1 条边，非连通
    int e3[][2] = {{1, 2}};
    BuildGraph(3, e3, 1);
    cout << "测试 3：无向图（3 个顶点，1 条边，非连通）" << endl;
    PrintGraph(3);
    cout << "  isTree(G) = " << (isTree(G) ? "true" : "false") << "（期望 false）" << endl;
    return 0;
}
