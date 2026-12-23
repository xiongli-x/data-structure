// ============================================================
// 文件：6.3.2_Graph_DFSTraverse.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.3.2 深度优先搜索（P217）
// 内容：深度优先搜索的总体框架 DFSTraverse + 基于邻接表的 DFS
// 说明：教材此处用抽象图类型 Graph，本例 typedef ALGraph Graph，用邻接表实现；
//       教材伪代码中的 TRUE/FALSE、visit(i) 在此补全为可编译的 C++ 实现。
// 注：教材伪代码中循环变量 i 未声明，已补 int i;
// 时间复杂度：O(|V|+|E|)（邻接表存储）   空间复杂度：O(|V|)（递归工作栈）
// ============================================================
#include <iostream>
using namespace std;

#define TRUE 1
#define FALSE 0
#define MAX_VERTEX_NUM 100          //图中顶点数目的最大值

// ---------- 6.2.2 邻接表存储结构（ALGraph） ----------
#define MaxVertexNum 100            //图中顶点数目的最大值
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

typedef ALGraph Graph;              //本例用邻接表作为抽象图类型 Graph 的实现

// ---------- 全局访问标记数组与图 ----------
// 教材 P217 第一个代码框：
//   bool visited[MAX_VERTEX_NUM];    //访问标记数组
bool visited[MAX_VERTEX_NUM];       //访问标记数组
ALGraph G;

void visit(int v) {                 //访问顶点 v（教材中为抽象操作 visit(i)，此处输出顶点数据）
    cout << G.vertices[v].data << " ";
}

// 基于邻接表的 DFS（教材 P217 第二个代码框，作为 DFSTraverse 调用的 DFS()）
void DFS(ALGraph G, int i) {
    int j;
    ArcNode *p;
    visit(i);                                   //访问初始顶点 i
    visited[i] = TRUE;                          //对 i 做已访问标记
    for (p = G.vertices[i].firstarc; p; p = p->nextarc) { //检测 i 的所有邻接点
        j = p->adjvex;
        if (visited[j] == FALSE)
            DFS(G, j);                          //j 为 i 的尚未访问的邻接点，递归访问 j
    }
}

// ---------- 教材 P217 代码框：深度优先遍历框架 ----------
void DFSTraverse(Graph G) {                     //对图 G 进行深度优先遍历
    int i;
    for (i = 0; i < G.vexnum; i++)
        visited[i] = FALSE;                     //初始化已访问标记数组
    for (i = 0; i < G.vexnum; i++)              //本代码从 v0 开始遍历
        if (!visited[i])                        //对尚未访问的顶点调用 DFS()
            DFS(G, i);
}

// ---------- 辅助函数：建立并打印教材图 6.11 的无向图 ----------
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

void BuildALGraph() {                           //教材图 6.11 的无向图：顶点 a~h
    const char *name = "abcdefgh";
    G.vexnum = 8; G.arcnum = 8;
    for (int i = 0; i < G.vexnum; i++) {
        G.vertices[i].data = name[i];
        G.vertices[i].firstarc = NULL;
    }
    int edges[][2] = {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}, {2, 6}, {3, 4}, {4, 7}};
    for (int k = 0; k < 8; k++) {               //无向图：每条边插入两个方向的弧
        InsertArc(edges[k][0], edges[k][1]);
        InsertArc(edges[k][1], edges[k][0]);
    }
}

void PrintALGraph() {
    cout << "图 G 的邻接表（顶点 a~h）：" << endl;
    for (int i = 0; i < G.vexnum; i++) {
        cout << "  " << G.vertices[i].data << " -> ";
        for (ArcNode *p = G.vertices[i].firstarc; p; p = p->nextarc)
            cout << G.vertices[p->adjvex].data << " ";
        cout << endl;
    }
}

int main() {
    BuildALGraph();
    PrintALGraph();
    cout << "DFSTraverse(G) 的深度优先遍历序列（从 a 开始）：";
    DFSTraverse(G);
    cout << endl;
    return 0;
}
