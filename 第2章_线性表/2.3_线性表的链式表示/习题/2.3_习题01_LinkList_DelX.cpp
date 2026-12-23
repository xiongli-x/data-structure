// ============================================================
// 文件：2.3_习题01_LinkList_DelX.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 01 题；答案见 2.3.8 答案与解析（P50）
// 内容：带头结点单链表上删除所有值为 x 的结点（Del_X_1 直接删除、Del_X_2 尾插法重建）
// 题目：在带头结点的单链表 L 中，删除所有值为 x 的结点，并释放其空间，假设值为 x 的
//       结点不唯一，试编写算法以实现上述操作。
// 算法思想：解法1：用 p 从头至尾扫描单链表，pre 指向 *p 结点的前驱。若 p 所指结点的
//           值为 x，则删除，并让 p 移向下一个结点，否则让 pre、p 指针同步后移一个结点。
//           解法2：采用尾插法建立单链表。用 p 指针扫描 L 的所有结点，当其值不为 x 时，
//           将其链接到 L 之后，否则将其释放。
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

// 解法1：用 p 从头至尾扫描单链表，pre 指向 *p 结点的前驱
void Del_X_1(LinkList &L, ElemType x) {
    LNode *p = L->next, *pre = L, *q;       // 置 p 和 pre 的初始值
    while (p != NULL) {
        if (p->data == x) {
            q = p;                          // q 指向被删结点
            p = p->next;
            pre->next = p;                  // 将 *q 结点从链表中断开
            free(q);                        // 释放 *q 结点的空间
        }
        else {                              // 否则，pre 和 p 同步后移
            pre = p;
            p = p->next;
        }                                   // else
    }                                       // while
}

// 解法2：采用尾插法建立单链表，将所有值不为 x 的结点重新链接到 L 之后
void Del_X_2(LinkList &L, ElemType x) {
    LNode *p = L->next, *r = L, *q;         // r 指向尾结点，其初值为头结点
    while (p != NULL) {
        if (p->data != x) {                 // *p 结点值不为 x 时将其链接到 L 尾部
            r->next = p;
            r = p;
            p = p->next;                    // 继续扫描
        }
        else {                              // *p 结点值为 x 时将其释放
            q = p;
            p = p->next;                    // 继续扫描
            free(q);                        // 释放空间
        }
    }                                       // while
    r->next = NULL;                         // 插入结束后置尾结点指针为 NULL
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
    // 解法 1 测试
    ElemType a1[] = {1, 2, 3, 2, 4, 2, 5};
    LinkList L1 = CreateList(a1, 7);
    cout << "解法1 原链表：";
    PrintList(L1);
    Del_X_1(L1, 2);
    cout << "删除所有 2 后：";
    PrintList(L1);
    DestroyList(L1);

    // 解法 2 测试
    ElemType a2[] = {2, 2, 1, 3, 2, 4, 2};
    LinkList L2 = CreateList(a2, 7);
    cout << "解法2 原链表：";
    PrintList(L2);
    Del_X_2(L2, 2);
    cout << "删除所有 2 后：";
    PrintList(L2);
    DestroyList(L2);
    return 0;
}
