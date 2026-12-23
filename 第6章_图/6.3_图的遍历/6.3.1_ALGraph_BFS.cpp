// ============================================================
// 文件：6.3.1_ALGraph_BFS.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.3.1 广度优先搜索（P215）
// 内容：基于邻接表的广度优先搜索 BFS(ALGraph G, int i)
// 说明：教材伪代码中的 TRUE/FALSE、InitQueue/EnQueue/DeQueue/QueueEmpty、
//       visit(i) 在此补全为可编译的 C++ 实现，辅助队列 Q 按教材写法作为全局变量。
// 注：教材伪代码中局部变量 v、w、p 未声明，已补 int v, w; ArcNode *p;
// 时间复杂度：O(|V|+|E|)（邻接表存储）   空间复杂度：O(|V|)（辅助队列 + visited 数组）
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

// ---------- 辅助队列 ----------
typedef int ElemType;
typedef struct {
    ElemType data[MaxVertexNum];
    int front, rear;
} SqQueue;

SqQueue Q;                          //辅助队列（教材伪代码中 Q 直接使用，此处作为全局变量）

void InitQueue(SqQueue &Q) { Q.front = Q.rear = 0; }
bool QueueEmpty(SqQueue Q) { return Q.front == Q.rear; }
bool EnQueue(SqQueue &Q, ElemType x) {
    if ((Q.rear + 1) % MaxVertexNum == Q.front) return false;
    Q.data[Q.rear] = x;
    Q.rear = (Q.rear + 1) % MaxVertexNum;
    return true;
}
bool DeQueue(SqQueue &Q, ElemType &x) {
    if (Q.front == Q.rear) return false;
    x = Q.data[Q.front];
    Q.front = (Q.front + 1) % MaxVertexNum;
    return true;
}

// ---------- 全局访问标记数组与图 ----------
bool visited[MAX_VERTEX_NUM];       //访问标记数组
ALGraph G;

void visit(int v) {                 //访问顶点 v（教材中为抽象操作 visit(i)，此处输出顶点数据）
    cout << G.vertices[v].data << " ";
}

// ---------- 教材 P215 代码框：基于邻接表的广度优先搜索 ----------
void BFS(ALGraph G, int i) {
    int v, w;
    ArcNode *p;
    visit(i);                                   //访问初始顶点 i
    visited[i] = TRUE;                          //对 i 做已访问标记
    EnQueue(Q, i);                              //顶点 i 入队
    while (!QueueEmpty(Q)) {
        DeQueue(Q, v);                          //队首顶点 v 出队
        for (p = G.vertices[v].firstarc; p; p = p->nextarc) { //检测 v 的所有邻接点
            w = p->adjvex;
            if (visited[w] == FALSE) {
                visit(w);                       //w 为 v 的尚未访问的邻接点，访问 w
                visited[w] = TRUE;              //对 w 做已访问标记
                EnQueue(Q, w);                  //顶点 w 入队
            }
        }
    }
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
    for (int i = 0; i < G.vexnum; i++) visited[i] = FALSE;
    InitQueue(Q);
    cout << "从顶点 a 出发调用 BFS(G, 0) 的遍历序列：";
    BFS(G, 0);
    cout << endl;
    return 0;
}
