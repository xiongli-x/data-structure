// ============================================================
// 文件：2.3_习题13_DLinkList_Locate.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 13 题；答案见 2.3.8 答案与解析（P56-P57）
// 内容：非循环双链表上的 Locate(L, x)：频度域自增并按访问频度递减重排
// 题目：设有一个带头结点的非循环双链表 L，其每个结点中除有 pre、data 和 next 域外，
//       还有一个访问频度域 freq，其值均初始化为零，每当在链表中进行一次 Locate(L, x)
//       运算时，令值为 x 的结点中 freq 域的值增 1，并使此链表中的结点保持按访问频度
//       递减的顺序排列，且最近访问的结点排在频度相同的结点之前，以便使频繁访问的结点
//       总是靠近表头，试写符上述要求的 Locate(L, x) 函数，返回找到结点的地址，类型为指针型。
// 算法思想：首先在双链表中查找数据值为 x 的结点，查到后，将结点从链表上摘下，然后顺着
//           结点的前驱查找该结点的插入位置（频度递减，且排在同频度的第一个，即向前找到
//           第一个比它的频度大的结点，插入位置为该结点之后），并插入到该位置。
// 时间复杂度：O(n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct DNode {
    ElemType data;
    struct DNode *pre, *next;
    int freq;
} DNode, *DLinkList;

DLinkList Locate(DLinkList &L, ElemType x) {
    DNode *p = L->next, *q;                 // p 为工作指针，q 为 p 的前驱，用于查找插入位置
    while (p && p->data != x)
        p = p->next;                        // 查找值为 x 的结点
    if (!p)
        exit(0);                            // 不存在值为 x 的结点
    else {
        p->freq++;                          // 令元素值为 x 的结点的 freq 域加 1
        if (p->pre == L || p->pre->freq > p->freq)
            return p;                       // p 是链表首结点，或 freq 值小于前驱
        if (p->next != NULL) p->next->pre = p->pre;
        p->pre->next = p->next;             // 将 p 结点从链表上摘下
        q = p->pre;                         // 以下查找 p 结点的插入位置
        while (q != L && q->freq <= p->freq)
            q = q->pre;
        p->next = q->next;
        if (q->next != NULL) q->next->pre = p;  // 将 p 结点排在同频率的第一个
        p->pre = q;
        q->next = p;
    }
    return p;                               // 返回值为 x 的结点的指针
}

// ---------- 测试辅助函数 ----------
DLinkList CreateDList(const ElemType a[], int n) {  // 建立带头结点的非循环双链表，freq 全 0
    DNode *L = (DNode *)malloc(sizeof(DNode));
    L->pre = NULL;
    L->next = NULL;
    L->freq = 0;
    DNode *r = L;
    for (int i = 0; i < n; i++) {
        DNode *s = (DNode *)malloc(sizeof(DNode));
        s->data = a[i];
        s->freq = 0;
        s->pre = r;
        s->next = NULL;
        r->next = s;
        r = s;
    }
    return L;
}

void PrintDList(const DLinkList &L) {       // 输出 data(freq)
    cout << "[";
    for (DNode *p = L->next; p != NULL; p = p->next) {
        if (p != L->next) cout << ", ";
        cout << p->data << "(" << p->freq << ")";
    }
    cout << "]" << endl;
}

void DestroyDList(DLinkList &L) {
    DNode *p = L;
    while (p != NULL) {
        DNode *q = p->next;
        free(p);
        p = q;
    }
    L = NULL;
}

int main() {
    ElemType a[] = {1, 2, 3, 4};
    DLinkList L = CreateDList(a, 4);
    cout << "初始双链表（data(freq)）：";
    PrintDList(L);

    DNode *p = Locate(L, 3);
    cout << "Locate(L, 3) 返回结点 data = " << p->data << "；链表：";
    PrintDList(L);                          // 3(1), 1(0), 2(0), 4(0)

    Locate(L, 1);
    cout << "Locate(L, 1) 后链表：";
    PrintDList(L);                          // 1(1), 3(1), 2(0), 4(0)：同频度最近访问在前

    Locate(L, 4);
    cout << "Locate(L, 4) 后链表：";
    PrintDList(L);                          // 4(1), 1(1), 3(1), 2(0)

    Locate(L, 4);
    cout << "再次 Locate(L, 4) 后链表：";
    PrintDList(L);                          // 4(2), 1(1), 3(1), 2(0)，4 已在表头不移动

    DestroyDList(L);
    return 0;
}
