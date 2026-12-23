// ============================================================
// 文件：2.3_习题02_LinkList_DeleteMin.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 02 题；答案见 2.3.8 答案与解析（P50-P51）
// 内容：带头结点单链表中删除一个最小值结点
// 题目：试编写在带头结点的单链表 L 中删除一个最小值结点的高效算法（假设该结点唯一）。
// 算法思想：用 p 从头至尾扫描单链表，pre 指向 *p 结点的前驱，用 minp 保存值最小的结点
//           指针（初值为 p），minpre 指向 *minp 结点的前驱（初值为 pre）。一边扫描，一边
//           比较，若 p->data 小于 minp->data，则将 p、pre 分别赋值给 minp、minpre。
//           当 p 扫描完毕时，minp 指向最小值结点，minpre 指向其前驱，再删除 minp 即可。
// 时间复杂度：O(n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

LinkList Delete_Min(LinkList &L) {
    LNode *pre = L, *p = pre->next;         // p 为工作指针，pre 指向其前驱
    LNode *minpre = pre, *minp = p;         // 保存最小值结点及其前驱
    while (p != NULL) {
        if (p->data < minp->data) {
            minp = p;                       // 找到比之前找到的最小值结点更小的结点
            minpre = pre;
        }
        pre = p;                            // 继续扫描下一个结点
        p = p->next;
    }
    minpre->next = minp->next;              // 删除最小值结点
    free(minp);
    return L;
}

// ---------- 测试辅助函数 ----------
LinkList CreateList(const ElemType a[], int n) {    // 尾插法建立带头结点的单链表
    LNode *L = (LNode *)malloc(sizeof(LNode));
    L->next = NULL;
    LNode *r = L;
    for (int i = 0; i < n; i++) {
        LNode *s = (LNode *)malloc(sizeof(LNode));
        s->data = a[i];
        s->next = NULL;
        r->next = s;
        r = s;
    }
    return L;
}

void PrintList(const LinkList &L) {
    cout << "[";
    for (LNode *p = L->next; p != NULL; p = p->next) {
        if (p != L->next) cout << ", ";
        cout << p->data;
    }
    cout << "]" << endl;
}

void DestroyList(LinkList &L) {
    LNode *p = L;
    while (p != NULL) {
        LNode *q = p->next;
        free(p);
        p = q;
    }
    L = NULL;
}

int main() {
    ElemType a[] = {5, 3, 8, 1, 7, 2, 9};
    LinkList L = CreateList(a, 7);
    cout << "原链表：";
    PrintList(L);

    Delete_Min(L);
    cout << "删除最小值结点后：";
    PrintList(L);                           // 最小值 1 被删除

    DestroyList(L);
    return 0;
}
