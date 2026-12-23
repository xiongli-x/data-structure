// ============================================================
// 文件：2.3_习题11_DLinkList_Symmetry.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 11 题；答案见 2.3.8 答案与解析（P55-P56）
// 内容：判断带头结点的循环双链表是否对称
// 题目：设计一个算法用于判断带头结点的循环双链表是否对称。
// 算法思想：让 p 从左向右扫描，q 从右向左扫描，直到它们指向同一结点（p==q，当循环双链
//           表中结点个数为奇数时）或相邻（p->next==q 或 q->prior==p，当结点个数为偶数时）
//           为止，若它们所指结点值相同，则继续进行下去，否则返回 0。若比较全部相等，返回 1。
// 时间复杂度：O(n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct DNode {
    ElemType data;
    struct DNode *prior, *next;
} DNode, *DLinkList;

int Symmetry(DLinkList L) {
    DNode *p = L->next, *q = L->prior;      // 两头工作指针
    while (p != q && p->next != q)          // 循环跳出条件
        if (p->data == q->data) {           // 所指结点值相同则继续比较
            p = p->next;
            q = q->prior;
        }
        else
            return 0;                       // 否则，返回 0
    return 1;                               // 比较结束后返回 1
}

// ---------- 测试辅助函数 ----------
DLinkList CreateCircularDList(const ElemType a[], int n) {   // 建立带头结点的循环双链表
    DNode *L = (DNode *)malloc(sizeof(DNode));
    L->prior = L;
    L->next = L;
    DNode *r = L;
    for (int i = 0; i < n; i++) {
        DNode *s = (DNode *)malloc(sizeof(DNode));
        s->data = a[i];
        s->prior = r;
        s->next = L;
        r->next = s;
        L->prior = s;
        r = s;
    }
    return L;
}

void PrintCircularDList(const DLinkList &L) {
    cout << "[";
    DNode *p = L->next;
    while (p != L) {
        if (p != L->next) cout << ", ";
        cout << p->data;
        p = p->next;
    }
    cout << "]" << endl;
}

void DestroyCircularDList(DLinkList &L) {
    DNode *p = L->next;
    while (p != L) {
        DNode *q = p->next;
        free(p);
        p = q;
    }
    free(L);
    L = NULL;
}

int main() {
    ElemType a1[] = {1, 2, 3, 2, 1};        // 奇数个结点，对称
    DLinkList L1 = CreateCircularDList(a1, 5);
    cout << "循环双链表 L1：";
    PrintCircularDList(L1);
    cout << "Symmetry(L1) = " << Symmetry(L1) << "（1 表示对称）" << endl;
    DestroyCircularDList(L1);

    ElemType a2[] = {1, 2, 3, 3, 2, 1};     // 偶数个结点，对称
    DLinkList L2 = CreateCircularDList(a2, 6);
    cout << "循环双链表 L2：";
    PrintCircularDList(L2);
    cout << "Symmetry(L2) = " << Symmetry(L2) << "（1 表示对称）" << endl;
    DestroyCircularDList(L2);

    ElemType a3[] = {1, 2, 3, 4, 1};        // 不对称
    DLinkList L3 = CreateCircularDList(a3, 5);
    cout << "循环双链表 L3：";
    PrintCircularDList(L3);
    cout << "Symmetry(L3) = " << Symmetry(L3) << "（0 表示不对称）" << endl;
    DestroyCircularDList(L3);
    return 0;
}
