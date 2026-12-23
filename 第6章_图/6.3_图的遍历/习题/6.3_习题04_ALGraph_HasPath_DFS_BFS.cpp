// ============================================================
// 文件：6.3_习题04_ALGraph_HasPath_DFS_BFS.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.3.4 本节试题精选
//       二、综合应用题 第 04 题；答案见 6.3.5 答案与解析（P224-P225）
// 题目：分别采用基于深度优先遍历和广度优先遍历算法判别以邻接表方式存储的有向图中是否存在
//       由顶点 vi 到顶点 vj 的路径（i≠j）。注意，算法中涉及的图的基本操作必须在此存储结构上实现。
// 算法思想：两个算法都从顶点 vi 出发，依次遍历图中每个顶点，直到搜索到顶点 vj，若能搜索到 vj，
//           则说明存在由 vi 到 vj 的路径。
//           ① 深度优先：访问 vi 的尚未访问的邻接点并递归；遇到 vj 时置 can_reach=true 并返回。
//           ② 广度优先：vi 入队；出队时检查其所有邻接点，若有 vj 则查找成功返回 1，否则将未访问的
//              邻接点置访问标记并入队；队空仍未找到则返回 0。
// 时间复杂度：O(|V|+|E|)    空间复杂度：O(|V|)
// 注：① 教材答案中 DFS 与 BFS 两段代码各自写了一次 int visited[MAXSIZE]={0};，同一文件内合并为
//        一个全局定义；
//     ② 教材中用抽象图类型 ALGraph 与 FirstNeighbor/NextNeighbor 描述，本例在邻接表存储结构上
//        实现这两个基本操作（顶点编号 1~n；有向图只统计出边邻接点）。
// ============================================================
#include <iostream>
using namespace std;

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

ALGraph G;
int visited[MAXSIZE] = {0};         //访问标记数组

// ---------- 辅助队列 ----------
typedef int ElemType;
typedef struct {
    ElemType data[MaxVertexNum];
    int front, rear;
} SqQueue;

SqQueue Q;                          //辅助队列（教材伪代码中直接使用 Q）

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

// ---------- 图的两个基本操作（在邻接表存储结构上实现，顶点编号 1~n） ----------
int FirstNeighbor(ALGraph G, int v) {           //求有向图 v 的第一个出边邻接点，不存在返回 -1
    if (G.vertices[v].firstarc == NULL) return -1;
    return G.vertices[v].firstarc->adjvex;
}

int NextNeighbor(ALGraph G, int v, int w) {     //求 v 的出边邻接点中 w 之后的下一个，不存在返回 -1
    ArcNode *p = G.vertices[v].firstarc;
    while (p != NULL) {
        if (p->adjvex == w)
            return p->nextarc ? p->nextarc->adjvex : -1;
        p = p->nextarc;
    }
    return -1;
}

// ---------- 教材 P224 代码框：深度优先遍历算法 ----------
void DFS(ALGraph G, int i, int j, bool &can_reach) {
//深度优先判断有向图 G 中顶点 vi 到顶点 vj 是否有路径，用 can_reach 来标识
    if (i == j) {
        can_reach = true;
        return;                     //i 就是 j
    }
    visited[i] = 1;                 //置访问标记
    for (int p = FirstNeighbor(G, i); p >= 0; p = NextNeighbor(G, i, p))
        if (!visited[p] && !can_reach)    //递归检测邻接点
            DFS(G, p, j, can_reach);
}

// ---------- 教材 P225 代码框：广度优先遍历算法 ----------
int BFS(ALGraph G, int i, int j) {
//广度优先判断有向图 G 中顶点 vi 到顶点 vj 是否有路径，若是，则返回 1，否则返回 0
    InitQueue(Q); EnQueue(Q, i);    //顶点 i 入队
    while (!QueueEmpty(Q)) {        //非空循环
        DeQueue(Q, i);              //队头顶点出队
        visited[i] = 1;             //置访问标记
        if (i == j) return 1;
        for (int p = FirstNeighbor(G, i); p >= 0; p = NextNeighbor(G, i, p)) {
                                        //检查所有邻接点
            if (p == j)
                return 1;           //若 p==j，则查找成功
            if (!visited[p]) {      //否则，顶点 p 入队
                EnQueue(Q, p);
                visited[p] = 1;
            }
        }
    }
    return 0;
}

// ---------- 辅助函数：建立 / 清空有向图的邻接表 ----------
void InsertArc(int u, int v) {                  //在 u 的邻接表尾部插入弧 u->v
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

void BuildGraph(int n, const int arcs[][2], int m) {    //有向图：顶点 1~n，arcs 中为 m 条弧 u->v
    G.vexnum = n; G.arcnum = m;
    for (int i = 1; i <= n; i++) {
        G.vertices[i].data = (char)('0' + i);   //顶点信息：字符 '1'~'9'
        G.vertices[i].firstarc = NULL;
    }
    for (int k = 0; k < m; k++)
        InsertArc(arcs[k][0], arcs[k][1]);
}

void PrintGraph(int n) {
    cout << "有向图的邻接表：" << endl;
    for (int i = 1; i <= n; i++) {
        cout << "  " << G.vertices[i].data << " -> ";
        for (ArcNode *p = G.vertices[i].firstarc; p; p = p->nextarc)
            cout << G.vertices[p->adjvex].data << " ";
        cout << endl;
    }
}

int main() {
    // 有向图：1->2, 1->3, 2->4, 3->4, 4->5, 5->2
    int arcs[][2] = {{1, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 5}, {5, 2}};
    BuildGraph(5, arcs, 6);
    PrintGraph(5);

    int cases[][2] = {{1, 5}, {5, 1}, {2, 3}};
    for (int k = 0; k < 3; k++) {
        int i = cases[k][0], j = cases[k][1];
        cout << "查询顶点 " << G.vertices[i].data << " 到顶点 " << G.vertices[j].data << "：" << endl;

        // 方法一：深度优先遍历
        for (int t = 0; t < MAXSIZE; t++) visited[t] = 0;   // reset visited
        bool can_reach = false;
        DFS(G, i, j, can_reach);
        cout << "  DFS: can_reach = " << (can_reach ? "true" : "false");

        // 方法二：广度优先遍历
        for (int t = 0; t < MAXSIZE; t++) visited[t] = 0;   // reset visited
        int r = BFS(G, i, j);
        cout << ",  BFS 返回值 = " << r << endl;
    }
    return 0;
}
