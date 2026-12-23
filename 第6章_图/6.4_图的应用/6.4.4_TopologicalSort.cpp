// ============================================================
// 文件：6.4.4_TopologicalSort.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.4.4 拓扑排序（P233-P234）
// 内容：基于邻接表存储结构的拓扑排序（AOV 网）
// 算法思想：① 从 AOV 网中选择一个没有前驱（入度为 0）的顶点并输出；
//           ② 从网中删除该顶点和所有以它为起点的有向边；
//           ③ 重复①和②，直到当前 AOV 网为空或网中不存在入度为 0 的顶点为止。
//           教材实现：先将所有入度为 0 的顶点入栈，然后反复出栈一个顶点并输出，
//           把从它出发的所有有向边删去（弧头顶点入度减 1），入度变为 0 的顶点入栈；
//           若输出顶点数 count 小于 vexnum，说明有向图中有回路，拓扑排序失败。
// 时间复杂度：O(|V|+|E|)（邻接表存储）   空间复杂度：O(|V|)
// 注：教材 P233-P234 代码中 p、v、S、indegree[]、print[] 未在函数内声明，
//     此处补全为：SqStack S；ArcNode *p；int v；全局数组 indegree[]、print[]。
// ============================================================
#include <iostream>
using namespace std;

typedef int VertexType;
typedef int ElemType;

#define MaxVertexNum 100

// ---------------- 邻接表存储结构 ----------------
typedef struct ArcNode {
    int adjvex;                                     // 该弧所指向的顶点的位置
    struct ArcNode *nextarc;                        // 指向下一条弧的指针
} ArcNode;

typedef struct VNode {
    VertexType data;                                // 顶点信息
    ArcNode *firstarc;                              // 指向第一条依附该顶点的弧的指针
} VNode, AdjList[MaxVertexNum];

typedef struct {
    AdjList vertices;                               // 邻接表
    int vexnum, arcnum;                             // 图的顶点数和弧数
} ALGraph;

typedef ALGraph Graph;                              // 与教材函数原型 bool TopologicalSort(Graph G) 一致

// ---------------- 栈（顺序栈） ----------------
typedef struct {
    ElemType data[MaxVertexNum];
    int top;
} SqStack;

// ---------------- 辅助数组（教材代码直接引用的全局变量） ----------------
int indegree[MaxVertexNum];                         // 当前各顶点的入度
int print[MaxVertexNum];                            // 按拓扑序依次记录输出的顶点

// 栈的基本操作（教材算法中直接调用 InitStack / Push / Pop / StackEmpty）
void InitStack(SqStack &S) {
    S.top = -1;
}

bool StackEmpty(SqStack S) {
    return S.top == -1;
}

bool Push(SqStack &S, ElemType x) {
    if (S.top == MaxVertexNum - 1)
        return false;
    S.data[++S.top] = x;
    return true;
}

bool Pop(SqStack &S, ElemType &x) {
    if (S.top == -1)
        return false;
    x = S.data[S.top--];
    return true;
}

// ---------------- 教材算法 ----------------
bool TopologicalSort(Graph G) {
    SqStack S;
    InitStack(S);                   // 初始化栈，存储入度为 0 的顶点
    int i;
    ArcNode *p;
    int v;
    for (i = 0; i < G.vexnum; i++)
        if (indegree[i] == 0)
            Push(S, i);             // 将所有入度为 0 的顶点入栈
    int count = 0;                  // 计数，记录当前已经输出的顶点数
    while (!StackEmpty(S)) {        // 栈不空，则存在入度为 0 的顶点
        Pop(S, i);                  // 栈顶元素出栈
        print[count++] = i;         // 输出顶点 i
        for (p = G.vertices[i].firstarc; p; p = p->nextarc) {
            // 将所有 i 指向的顶点的入度减 1，并且将入度减为 0 的顶点压入栈 S
            v = p->adjvex;
            if (!(--indegree[v]))
                Push(S, v);         // 入度为 0，则入栈
        }
    }
    if (count < G.vexnum)
        return false;               // 排序失败，有向图中有回路
    else
        return true;                // 拓扑排序成功
}

// ---------------- 辅助函数 ----------------
void InitGraph(ALGraph &G, int n) {             // 初始化有 n 个顶点、尚无边的 AOV 网
    G.vexnum = n;
    G.arcnum = 0;
    for (int i = 0; i < n; i++) {
        G.vertices[i].data = i + 1;             // 顶点编号为 1~n
        G.vertices[i].firstarc = NULL;
        indegree[i] = 0;
        print[i] = -1;
    }
}

void AddArc(ALGraph &G, int u, int v) {         // 添加有向边 <u,v>（u、v 为顶点编号 1~n）
    int i = u - 1, j = v - 1;
    ArcNode *p = new ArcNode;
    p->adjvex = j;
    p->nextarc = G.vertices[i].firstarc;        // 头插法插入邻接表
    G.vertices[i].firstarc = p;
    G.arcnum++;
    indegree[j]++;                              // 弧头顶点的入度加 1
}

// 教学示例 1：图 6.22 的有向无环图（5 个顶点 1~5，边 1→4, 1→2, 2→4, 2→3, 4→3, 4→5, 3→5）
void CreateAOVGraph(ALGraph &G) {
    InitGraph(G, 5);
    AddArc(G, 1, 4);
    AddArc(G, 1, 2);
    AddArc(G, 2, 4);
    AddArc(G, 2, 3);
    AddArc(G, 4, 3);
    AddArc(G, 4, 5);
    AddArc(G, 3, 5);
}

// 教学示例 2：含回路的有向图（3 个顶点 1~3，边 1→2, 2→3, 3→1），用于验证排序失败的情况
void CreateCycleGraph(ALGraph &G) {
    InitGraph(G, 3);
    AddArc(G, 1, 2);
    AddArc(G, 2, 3);
    AddArc(G, 3, 1);
}

void PrintAdjList(ALGraph G) {
    for (int i = 0; i < G.vexnum; i++) {
        cout << "  顶点 " << G.vertices[i].data << "（入度 " << indegree[i] << "）：";
        for (ArcNode *p = G.vertices[i].firstarc; p; p = p->nextarc)
            cout << "→" << G.vertices[p->adjvex].data;
        cout << endl;
    }
}

int main() {
    ALGraph G;
    CreateAOVGraph(G);
    cout << "示例 1：图 6.22 的 AOV 网" << endl;
    PrintAdjList(G);

    cout << endl << "TopologicalSort(G) 执行过程：" << endl;
    for (int i = 0; i < G.vexnum; i++) print[i] = -1;
    bool ok = TopologicalSort(G);
    cout << "返回值：" << (ok ? "true" : "false") << endl;
    cout << "拓扑排序序列：";
    if (ok) {
        for (int i = 0; i < G.vexnum; i++) cout << G.vertices[print[i]].data << " ";
        cout << endl;
    } else {
        cout << "（排序失败，有向图中有回路）" << endl;
    }

    ALGraph G2;
    CreateCycleGraph(G2);
    cout << endl << "示例 2：含回路的有向图（1→2, 2→3, 3→1）" << endl;
    PrintAdjList(G2);
    bool ok2 = TopologicalSort(G2);
    cout << "返回值：" << (ok2 ? "true" : "false") << "（false 表示排序失败，有向图中有回路）" << endl;
    return 0;
}
