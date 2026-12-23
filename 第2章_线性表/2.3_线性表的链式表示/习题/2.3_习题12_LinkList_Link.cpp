// ============================================================
// 文件：2.3_习题12_LinkList_Link.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 12 题；答案见 2.3.8 答案与解析（P56）
// 内容：将循环单链表 h2 链接到循环单链表 h1 之后，链接后仍保持循环链表形式
// 题目：有两个循环单链表，链表头指针分别为 h1 和 h2，编写一个函数将链表 h2 链接到
//       链表 h1 之后，要求链接后的链表仍保持循环链表形式。
// 算法思想：先找到两个链表的尾指针，将第一个链表的尾指针与第二个链表的头结点链接起来，
//           再使之成为循环的。
// 时间复杂度：O(m+n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

// 将循环链表 h2 链接到循环链表 h1 之后，使之仍保持循环链表的形式
LinkList Link(LinkList &h1, LinkList &h2) {
    LNode *p, *q;                           // 分别指向两个链表的尾结点
    p = h1;
    while (p->next != h1)                   // 寻找 h1 的尾结点
        p = p->next;
    q = h2;
    while (q->next != h2)                   // 寻找 h2 的尾结点
        q = q->next;
    p->next = h2;                           // 将 h2 链接到 h1 之后
    q->next = h1;                           // 令 h2 的尾结点指向 h1
    return h1;
}

// ---------- 测试辅助函数 ----------
LinkList CreateCircularList(const ElemType a[], int n) {    // 建立带头结点的循环单链表
    LNode *L = (LNode *)malloc(sizeof(LNode));
    L->data = 0;                            // 头结点数据域置 0（仅作标识）
    L->next = L;
    LNode *r = L;
    for (int i = 0; i < n; i++) {
        LNode *s = (LNode *)malloc(sizeof(LNode));
        s->data = a[i];
        s->next = L;
        r->next = s;
        r = s;
    }
    return L;
}

void PrintCircularList(const LinkList &L) {     // 从 L->next 开始遍历一圈
    cout << "[";
    for (LNode *p = L->next; p != L; p = p->next) {
        if (p != L->next) cout << ", ";
        cout << p->data;
    }
    cout << "]" << endl;
}

void DestroyCircularList(LinkList &L) {
    LNode *p = L->next;
    while (p != L) {
        LNode *q = p->next;
        free(p);
        p = q;
    }
    free(L);
    L = NULL;
}

int main() {
    ElemType a[] = {1, 2, 3};
    ElemType b[] = {4, 5};
    LinkList h1 = CreateCircularList(a, 3);
    LinkList h2 = CreateCircularList(b, 2);
    cout << "循环链表 h1：";
    PrintCircularList(h1);
    cout << "循环链表 h2：";
    PrintCircularList(h2);

    h1 = Link(h1, h2);
    cout << "链接后（沿 h1 绕一圈，中间的 0 为 h2 的头结点）：";
    PrintCircularList(h1);                  // 1, 2, 3, h2头结点数据, 4, 5

    // 确认仍为循环：从 h1->next 走 7 步回到 h1
    LNode *p = h1->next;
    int len = 0;
    while (p != h1) { p = p->next; len++; }
    cout << "链接后环中总结点数（含两个头结点）：" << len + 1 << endl;

    DestroyCircularList(h1);                // h2 已并入 h1，一并释放
    return 0;
}
