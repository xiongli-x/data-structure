// ============================================================
// 文件：6.2.2_ALGraph_AdjList.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.2.2 邻接表法（P204）
// 内容：图的邻接表存储结构定义（ArcNode、VNode、ALGraph）
// 说明：邻接表是指对图 G 中的每个顶点 vi 建立一个单链表，第 i 个单链表中的
//       结点表示依附于顶点 vi 的边（有向图中是以 vi 为尾的弧）。边表的头指针
//       与顶点的数据信息采用顺序存储，称为顶点表。邻接表包含顶点表结点和
//       边表结点两类结点。
// 注：教材 P204 结构体代码使用了 VertexType、InfoType，但未给出它们的定义，
//     本文件补充 typedef char VertexType;（InfoType 仅出现在注释中，无需定义）。
// 时间复杂度：O(n + e)（建立邻接表）   空间复杂度：O(|V| + 2|E|)（无向图）
// ============================================================
#include <iostream>
using namespace std;

#define MaxVertexNum 100            //图中顶点数目的最大值
typedef char VertexType;            //顶点信息的数据类型（教材未给出，补充定义）
typedef struct ArcNode{             //边表结点
    int adjvex;                     //该弧所指向的顶点的位置
    struct ArcNode *nextarc;        //指向下一条弧的指针
    //InfoType info;                //网的边权值
}ArcNode;
typedef struct VNode{               //顶点表结点
    VertexType data;                //顶点信息
    ArcNode *firstarc;              //指向第一条依附该顶点的弧的指针
}VNode,AdjList[MaxVertexNum];
typedef struct{
    AdjList vertices;               //邻接表
    int vexnum,arcnum;              //图的顶点数和弧数
}ALGraph;                           //ALGraph 是以邻接表存储的图类型

// 辅助函数：在顶点 u 的边表尾部追加一个邻接点 v 的边表结点
void AppendArc(ALGraph &G, int u, int v) {
    ArcNode *s = new ArcNode;
    s->adjvex = v;
    s->nextarc = NULL;
    if (G.vertices[u].firstarc == NULL) {
        G.vertices[u].firstarc = s;
    } else {
        ArcNode *p = G.vertices[u].firstarc;
        while (p->nextarc != NULL) p = p->nextarc;
        p->nextarc = s;
    }
}

// 辅助函数：向无向图中添加一条边 (u, v)，在邻接表中存储两次
void AddUndirectedEdge(ALGraph &G, int u, int v) {
    AppendArc(G, u, v);
    AppendArc(G, v, u);
    G.arcnum++;
}

// 辅助函数：打印邻接表
void PrintAdjList(const ALGraph &G) {
    for (int i = 0; i < G.vexnum; i++) {
        cout << "  " << G.vertices[i].data << " -> ";
        for (ArcNode *p = G.vertices[i].firstarc; p != NULL; p = p->nextarc)
            cout << G.vertices[p->adjvex].data << " ";
        cout << "^" << endl;
    }
}

int main() {
    ALGraph G;
    G.vexnum = 5;
    G.arcnum = 0;
    // 顶点：1 2 3 4 5（图 6.7 的无向图）
    for (int i = 0; i < G.vexnum; i++) {
        G.vertices[i].data = char('1' + i);
        G.vertices[i].firstarc = NULL;
    }
    // 边：(1,2) (1,5) (2,5) (2,3) (2,4) (3,4) (4,5)
    AddUndirectedEdge(G, 0, 1);
    AddUndirectedEdge(G, 0, 4);
    AddUndirectedEdge(G, 1, 4);
    AddUndirectedEdge(G, 1, 2);
    AddUndirectedEdge(G, 1, 3);
    AddUndirectedEdge(G, 2, 3);
    AddUndirectedEdge(G, 3, 4);

    cout << "无向图 G（图 6.7）的邻接表，顶点数：" << G.vexnum
         << "，边数：" << G.arcnum << endl;
    PrintAdjList(G);

    // 无向图中顶点的度等于其邻接表中边表结点的个数
    cout << "各顶点的度：";
    for (int i = 0; i < G.vexnum; i++) {
        int deg = 0;
        for (ArcNode *p = G.vertices[i].firstarc; p != NULL; p = p->nextarc)
            deg++;
        cout << G.vertices[i].data << "=" << deg << " ";
    }
    cout << endl;
    return 0;
}
