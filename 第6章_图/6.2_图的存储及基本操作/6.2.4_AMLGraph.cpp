// ============================================================
// 文件：6.2.4_AMLGraph.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.2.4 邻接多重表（P205）
// 内容：无向图的邻接多重表存储结构（边结点 EBox、顶点结点 VexBox）
// 说明：邻接多重表是无向图的一种链式存储结构。每条边用一个边结点表示：
//       ivex、jvex 存放该边依附的两个顶点的编号；ilink 指向依附于顶点 ivex
//       的下一条边；jlink 指向依附于顶点 jvex 的下一条边；info 存放该边的信息。
//       每个顶点用一个顶点结点表示：data 存放顶点信息，firstedge 指向依附于
//       该顶点的第一条边。每条边只用一个结点表示（而邻接表用两个结点）。
// 注：教材 P205 仅以域示意图给出结点结构，未给出完整 C 语言代码框；本文件
//     严格按教材所列域名整理为结构体，并构造图 6.10 的无向图进行演示。
// 时间复杂度：O(n + e)（建立）   空间复杂度：O(n + e)
// ============================================================
#include <iostream>
using namespace std;

#define MaxVertexNum 100            //图中顶点数目的最大值
typedef char VertexType;            //顶点数据类型
typedef int InfoType;               //边的相关信息类型

typedef struct EBox {               //边结点
    int ivex, jvex;                 //该边依附的两个顶点的编号
    struct EBox *ilink, *jlink;     //依附于顶点 ivex、jvex 的下一条边
    //InfoType info;                //该边的相关信息
} EBox;

typedef struct VexBox {             //顶点结点
    VertexType data;                //顶点信息
    EBox *firstedge;                //指向依附于该顶点的第一条边
} VexBox;

typedef struct {
    VexBox adjmulist[MaxVertexNum]; //顶点结点顺序存储
    int vexnum, edgenum;            //图的顶点数和边数
} AMLGraph;

// 辅助函数：向邻接多重表中添加一条无向边 (u, v)，仅生成一个边结点
void AddEdge(AMLGraph &G, int u, int v) {
    EBox *p = new EBox;
    p->ivex = u;
    p->jvex = v;
    // 头插到顶点 u 的边链表（经 ilink 相连，p->ivex == u）
    p->ilink = G.adjmulist[u].firstedge;
    G.adjmulist[u].firstedge = p;
    // 头插到顶点 v 的边链表（经 jlink 相连，p->jvex == v）
    p->jlink = G.adjmulist[v].firstedge;
    G.adjmulist[v].firstedge = p;
    G.edgenum++;
}

int main() {
    AMLGraph G;
    G.vexnum = 5;
    G.edgenum = 0;
    // 顶点：a b c d e（图 6.10 的无向图）
    const char name[5] = {'a', 'b', 'c', 'd', 'e'};
    for (int i = 0; i < G.vexnum; i++) {
        G.adjmulist[i].data = name[i];
        G.adjmulist[i].firstedge = NULL;
    }
    // 边：(a,b) (a,d) (b,c) (c,d) (c,e) (b,e)
    AddEdge(G, 0, 1);
    AddEdge(G, 0, 3);
    AddEdge(G, 1, 2);
    AddEdge(G, 2, 3);
    AddEdge(G, 2, 4);
    AddEdge(G, 1, 4);

    cout << "无向图 G（图 6.10）的邻接多重表，顶点数：" << G.vexnum
         << "，边数：" << G.edgenum << endl;
    for (int i = 0; i < G.vexnum; i++) {
        cout << "  " << G.adjmulist[i].data << " 依附的边：";
        EBox *p = G.adjmulist[i].firstedge;
        int deg = 0;
        while (p != NULL) {
            if (p->ivex == i) {                     // 当前边以 i 为 ivex，沿 ilink 前进
                cout << "(" << name[p->ivex] << "," << name[p->jvex] << ") ";
                p = p->ilink;
            } else {                                // 当前边以 i 为 jvex，沿 jlink 前进
                cout << "(" << name[p->jvex] << "," << name[p->ivex] << ") ";
                p = p->jlink;
            }
            deg++;
        }
        cout << "| 度=" << deg << endl;
    }
    return 0;
}
