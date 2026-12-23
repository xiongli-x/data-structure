// ============================================================
// 文件：6.4_习题10_HNODE_RouterLSI.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.4.6 本节试题精选
//      二、综合应用题 第 10 题；答案见 6.4.7 答案与解析（P259）
// 题目：[2014 统考真题] 路由器 R1 运行 OSPF 协议，下表是 R1 维护的主要链路状态
//       信息（LSI），据此构造出网络拓扑图。要求：
//       1）该网络可抽象为数据结构中的哪种逻辑结构？
//       2）设计合理的链式存储结构保存 LSI，给出数据类型定义并画出示意图；
//       3）按 Dijkstra 策略依次给出 R1 到达各子网的最短路径及费用。
// 内容：答案给出的链式存储结构数据类型定义（LinkNode/NetNode/ArcNode/HNODE），
//       并用其按 P259 示意图构造 R1~R4 的 LSI 邻接表后打印验证。
// 算法思想：网络抽象为无向图；路由器作为表头结点（HNODE），链路（Flag=1）与直连
//           网络（Flag=2）作为弧结点（ArcNode）链接在表头结点之后，构成邻接表。
// 时间复杂度：构造 O(n+e)   空间复杂度：O(n+e)
// 注：教材 P259 印刷有误：union 中 "NetNode Nnode" 缺分号；"Unsigned int Metric"
//     与 "Struct hNode *next" 的大小写有误，已分别修正为 unsigned 与 struct。
// ============================================================
#include <iostream>
using namespace std;

// ---------- 教材代码（P259）：LSI 的链式存储结构类型定义 ----------
typedef struct{
    unsigned int ID, IP;
}LinkNode;                          // Link 的结构
typedef struct{
    unsigned int Prefix, Mask;
}NetNode;                           // Net 的结构
typedef struct Node{                // Flag=1 为 Link;Flag=2 为 Net
    int Flag;
    union{
        LinkNode Lnode;
        NetNode Nnode;
    }LinkORNet;
    unsigned int Metric;
    struct Node *next;
}ArcNode;                           // 弧结点
typedef struct hNode{
    unsigned int RouterID;
    ArcNode *LN_link;
    struct hNode *next;
}HNODE;                             // 表头结点

// ---------- 辅助函数 ----------
unsigned int MakeIP(unsigned int a, unsigned int b, unsigned int c, unsigned int d) {
    return (a << 24) | (b << 16) | (c << 8) | d;
}

void PrintIP(unsigned int ip) {
    cout << ((ip >> 24) & 255) << "." << ((ip >> 16) & 255) << "."
         << ((ip >> 8) & 255) << "." << (ip & 255);
}

ArcNode *NewLink(unsigned int id, unsigned int ip, unsigned int metric) {
    ArcNode *p = new ArcNode;
    p->Flag = 1;
    p->LinkORNet.Lnode.ID = id;
    p->LinkORNet.Lnode.IP = ip;
    p->Metric = metric;
    p->next = NULL;
    return p;
}

ArcNode *NewNet(unsigned int prefix, unsigned int mask, unsigned int metric) {
    ArcNode *p = new ArcNode;
    p->Flag = 2;
    p->LinkORNet.Nnode.Prefix = prefix;
    p->LinkORNet.Nnode.Mask = mask;
    p->Metric = metric;
    p->next = NULL;
    return p;
}

void AppendArc(HNODE &h, ArcNode *p) {
    if (h.LN_link == NULL) {
        h.LN_link = p;
        return;
    }
    ArcNode *q = h.LN_link;
    while (q->next != NULL) q = q->next;
    q->next = p;
}

void AddLink(HNODE &h, unsigned int id, unsigned int ip, unsigned int metric) {
    AppendArc(h, NewLink(id, ip, metric));
}

void AddNet(HNODE &h, unsigned int prefix, unsigned int mask, unsigned int metric) {
    AppendArc(h, NewNet(prefix, mask, metric));
}

// 打印以 h 为表头结点的 LSI 表
void PrintLSI(HNODE *h) {
    cout << "路由器 ";
    PrintIP(h->RouterID);
    cout << " 的 LSI：" << endl;
    for (ArcNode *p = h->LN_link; p != NULL; p = p->next) {
        cout << "  Flag=" << p->Flag;
        if (p->Flag == 1) {
            cout << " [Link] 所连路由 ID=";
            PrintIP(p->LinkORNet.Lnode.ID);
            cout << "，本地 IP=";
            PrintIP(p->LinkORNet.Lnode.IP);
        } else {
            cout << " [Net]  目的网络=";
            PrintIP(p->LinkORNet.Nnode.Prefix);
            cout << "，掩码=";
            PrintIP(p->LinkORNet.Nnode.Mask);
        }
        cout << "，Metric=" << p->Metric << endl;
    }
}

void DestroyLSI(HNODE *h) {
    ArcNode *p = h->LN_link;
    while (p != NULL) {
        ArcNode *q = p->next;
        delete p;
        p = q;
    }
    h->LN_link = NULL;
}

int main() {
    // 按教材 P259 示意图构造四台路由器的 LSI 邻接表
    HNODE R1, R2, R3, R4;
    R1.RouterID = MakeIP(10, 1, 1, 1);
    R2.RouterID = MakeIP(10, 1, 1, 2);
    R3.RouterID = MakeIP(10, 1, 1, 5);
    R4.RouterID = MakeIP(10, 1, 1, 6);
    R1.LN_link = R2.LN_link = R3.LN_link = R4.LN_link = NULL;
    R1.next = &R2;
    R2.next = &R3;
    R3.next = &R4;
    R4.next = NULL;

    AddLink(R1, MakeIP(10, 1, 1, 2),  MakeIP(10, 1, 1, 1),  3);
    AddLink(R1, MakeIP(10, 1, 1, 5),  MakeIP(10, 1, 1, 9),  2);
    AddNet (R1, MakeIP(192, 1, 1, 0), MakeIP(255, 255, 255, 0), 1);

    AddLink(R2, MakeIP(10, 1, 1, 1),  MakeIP(10, 1, 1, 2),  3);
    AddLink(R2, MakeIP(10, 1, 1, 6),  MakeIP(10, 1, 1, 13), 4);
    AddNet (R2, MakeIP(192, 1, 6, 0), MakeIP(255, 255, 255, 0), 1);

    AddLink(R3, MakeIP(10, 1, 1, 6),  MakeIP(10, 1, 1, 5),  6);
    AddLink(R3, MakeIP(10, 1, 1, 1),  MakeIP(10, 1, 1, 10), 2);
    AddNet (R3, MakeIP(192, 1, 5, 0), MakeIP(255, 255, 255, 0), 1);

    AddLink(R4, MakeIP(10, 1, 1, 5),  MakeIP(10, 1, 1, 6),  6);
    AddLink(R4, MakeIP(10, 1, 1, 2),  MakeIP(10, 1, 1, 14), 4);
    AddNet (R4, MakeIP(192, 1, 7, 0), MakeIP(255, 255, 255, 0), 1);

    cout << "== 各路由器 LSI 的链式存储（邻接表）==" << endl;
    for (HNODE *h = &R1; h != NULL; h = h->next)
        PrintLSI(h);

    for (HNODE *h = &R1; h != NULL; h = h->next)
        DestroyLSI(h);
    return 0;
}
