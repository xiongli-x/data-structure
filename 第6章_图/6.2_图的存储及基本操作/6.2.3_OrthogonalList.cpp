// ============================================================
// 文件：6.2.3_OrthogonalList.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.2.3 十字链表（P204-P205）
// 内容：有向图的十字链表存储结构（弧结点 ArcNode、顶点结点 VNode）
// 说明：十字链表是有向图的一种链式存储结构。每条弧用一个弧结点表示，每个
//       顶点用一个顶点结点表示：
//       弧结点：tailvex、headvex 存放弧尾、弧头顶点编号；hlink 指向弧头相同
//               的下一条弧；tlink 指向弧尾相同的下一条弧；info 为弧的相关信息。
//       顶点结点：data 存放顶点数据；firstin 指向以该顶点为弧头的第一条弧；
//               firstout 指向以该顶点为弧尾的第一条弧。
// 注：教材 P204-P205 仅以域示意图给出结点结构，未给出完整 C 语言代码框；本文件
//     严格按教材所列域名整理为结构体，并构造图 6.9 的有向图进行演示。
// 时间复杂度：O(n + e)（建立）   空间复杂度：O(n + e)
// ============================================================
#include <iostream>
using namespace std;

#define MaxVertexNum 100            //图中顶点数目的最大值
typedef char VertexType;            //顶点数据类型
typedef int InfoType;               //弧的相关信息类型

typedef struct ArcNode {            //弧结点
    int tailvex, headvex;           //该弧的弧尾、弧头顶点的编号
    struct ArcNode *hlink, *tlink;  //弧头相同的下一条弧、弧尾相同的下一条弧
    //InfoType info;                //该弧的相关信息
} ArcNode;

typedef struct VNode {              //顶点结点
    VertexType data;                //顶点数据信息
    ArcNode *firstin, *firstout;    //以该顶点为弧头、弧尾的第一条弧
} VNode;

typedef struct {
    VNode xlist[MaxVertexNum];      //顶点结点顺序存储
    int vexnum, arcnum;             //图的顶点数和弧数
} OLGraph;

// 辅助函数：向十字链表中添加一条弧 <tail, head>
void AddArc(OLGraph &G, int tail, int head) {
    ArcNode *p = new ArcNode;
    p->tailvex = tail;
    p->headvex = head;
    p->hlink = NULL;
    p->tlink = NULL;
    // 挂到弧尾 tail 的出弧链（尾链 tlink）尾部
    if (G.xlist[tail].firstout == NULL) {
        G.xlist[tail].firstout = p;
    } else {
        ArcNode *q = G.xlist[tail].firstout;
        while (q->tlink != NULL) q = q->tlink;
        q->tlink = p;
    }
    // 挂到弧头 head 的入弧链（头链 hlink）尾部
    if (G.xlist[head].firstin == NULL) {
        G.xlist[head].firstin = p;
    } else {
        ArcNode *q = G.xlist[head].firstin;
        while (q->hlink != NULL) q = q->hlink;
        q->hlink = p;
    }
    G.arcnum++;
}

int main() {
    OLGraph G;
    G.vexnum = 4;
    G.arcnum = 0;
    // 顶点：V1 V2 V3 V4（图 6.9 的有向图）
    const char *name[4] = {"V1", "V2", "V3", "V4"};
    for (int i = 0; i < G.vexnum; i++) {
        G.xlist[i].data = char('0' + i);    // 用 0~3 编号标识 V1~V4
        G.xlist[i].firstin = NULL;
        G.xlist[i].firstout = NULL;
    }
    // 图 6.9 的 7 条弧：<V1,V2> <V1,V3> <V3,V1> <V3,V4> <V4,V1> <V4,V2> <V4,V3>
    AddArc(G, 0, 1);
    AddArc(G, 0, 2);
    AddArc(G, 2, 0);
    AddArc(G, 2, 3);
    AddArc(G, 3, 0);
    AddArc(G, 3, 1);
    AddArc(G, 3, 2);

    cout << "有向图 G（图 6.9）的十字链表，顶点数：" << G.vexnum
         << "，弧数：" << G.arcnum << endl;
    for (int i = 0; i < G.vexnum; i++) {
        int outdeg = 0, indeg = 0;
        cout << "  " << name[i] << " 出弧：";
        for (ArcNode *p = G.xlist[i].firstout; p != NULL; p = p->tlink) {
            cout << name[p->tailvex] << "->" << name[p->headvex] << " ";
            outdeg++;
        }
        cout << " | 入弧：";
        for (ArcNode *p = G.xlist[i].firstin; p != NULL; p = p->hlink) {
            cout << name[p->tailvex] << "->" << name[p->headvex] << " ";
            indeg++;
        }
        cout << " | 出度=" << outdeg << " 入度=" << indeg << endl;
    }
    return 0;
}
