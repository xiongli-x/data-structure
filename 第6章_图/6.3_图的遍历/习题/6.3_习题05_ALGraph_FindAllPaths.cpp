// ============================================================
// 文件：6.3_习题05_ALGraph_FindAllPaths.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.3.4 本节试题精选
//       二、综合应用题 第 05 题；答案见 6.3.5 答案与解析（P225）
// 题目：假设图用邻接表表示，设计一个算法，输出从顶点 Vi 到顶点 Vj 的所有简单路径。
// 算法思想：采用基于递归的深度优先遍历算法，从顶点 u 出发，递归深度优先遍历图中顶点，若访问
//           到顶点 v，则输出该搜索路径上的顶点。为此设置一个 path 数组存放路径上的顶点（初始为
//           空），d 表示路径长度（初始为 -1）。查找从 u 到 v 的简单路径过程为 FindPath()：
//           ① FindPath(G,u,v,path,d)：d++; path[d]=u；若找到 u 的未访问的相邻顶点 u1，则继续
//              下去，否则置 visited[u]=0 并返回。
//           ② FindPath(G,u1,v,path,d)：d++; path[d]=u1；若找到 u1 的未访问的相邻顶点 u2，则继续
//              下去，否则置 visited[u1]=0。
//           ③ 以此类推，继续上述递归过程，直到 ui=v，输出 path。
// 时间复杂度：O(|V|+|E|)（每条边最多被访问一次，输出路径另计）    空间复杂度：O(|V|)
// 注：① 教材代码写作 AGraph *G 且用 G->adjlist[u].firstarc，与 6.2 节 ALGraph 定义中顶点表
//        域 vertices 不一致，此处 typedef ALGraph AGraph，并统一写作 G->vertices[u].firstarc；
//     ② 教材伪代码中的 print(path[]) 补全为 print(path, d)，输出 path[0..d] 上的顶点；
//     ③ 教材中 visited 数组未声明，此处补 int visited[MAXSIZE] = {0};（visited[u]=1 置已访问，
//        visited[u]=0 恢复环境）。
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

typedef ALGraph AGraph;             //教材本题代码中图类型记为 AGraph
AGraph G;
int visited[MAXSIZE] = {0};         //访问标记数组

// ---------- 辅助函数：输出路径上的顶点（对应教材伪代码 print(path[])） ----------
void print(int path[], int d) {     //path[0..d] 为当前路径上的顶点编号
    for (int i = 0; i <= d; i++) {
        cout << G.vertices[path[i]].data;
        if (i < d) cout << " -> ";
    }
    cout << endl;
}

// ---------- 教材 P225 代码框：输出从 u 到 v 的所有简单路径 ----------
void FindPath(AGraph *G, int u, int v, int path[], int d) {
    int w;
    ArcNode *p;
    d++;                                //路径长度增 1
    path[d] = u;                        //将当前顶点添加到路径中
    visited[u] = 1;                     //置已访问标记
    if (u == v)                         //找到一条路径则输出
        print(path, d);                 //输出路径上的顶点
    p = G->vertices[u].firstarc;        //p 指向 u 的第一个相邻点
    while (p != NULL) {
        w = p->adjvex;
        if (visited[w] == 0)            //若顶点 w 未访问，递归访问它
            FindPath(G, w, v, path, d);
        p = p->nextarc;                 //p 指向 u 的下一个相邻点
    }
    visited[u] = 0;                     //恢复环境，使该顶点可重新使用
}

// ---------- 辅助函数：建立 / 清空有向图的邻接表 ----------
void InsertArc(int u, int v) {          //在 u 的邻接表尾部插入弧 u->v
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
    // 有向图：1->2, 1->3, 2->4, 3->4, 4->5, 2->5
    int arcs[][2] = {{1, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 5}, {2, 5}};
    BuildGraph(5, arcs, 6);
    PrintGraph(5);

    int path[MAXSIZE];                  //path 数组存放路径上的顶点（初始为空）
    cout << "从顶点 1 到顶点 5 的所有简单路径：" << endl;
    FindPath(&G, 1, 5, path, -1);       //d 初始为 -1

    cout << "从顶点 5 到顶点 1 的所有简单路径（不存在，无输出）：" << endl;
    FindPath(&G, 5, 1, path, -1);
    cout << "（输出结束）" << endl;
    return 0;
}
