// ============================================================
// 文件：2.3_习题10_LinkList_Pattern.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 10 题；答案见 2.3.8 答案与解析（P55）
// 内容：判断序列 B 是否为序列 A 的连续子序列（两个单链表均不带头结点）
// 题目：两个整数序列 A = a1, a2, a3, ..., am 和 B = b1, b2, b3, ..., bn 已经存入两个
//       单链表中，设计一个算法，判断序列 B 是否是序列 A 的连续子序列。
// 算法思想：操作从两个链表的第一个结点开始，若对应数据相等，则后移指针；若对应数据
//           不等，则 A 链表从上次开始比较结点的后继开始，B 链表仍从第一个结点开始比较，
//           直到 B 链表到尾表示匹配成功。A 链表到尾而 B 链表未到尾表示失败。操作中应
//           记住 A 链表每次的开始结点，以便下次匹配时好从其后继开始。
// 时间复杂度：O(m*n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

int Pattern(LinkList A, LinkList B) {
    LNode *p = A;                           // p 为 A 链表的工作指针，本题假定 A 和 B 均无头结点
    LNode *pre = p;                         // pre 记住每趟比较中 A 链表的开始结点
    LNode *q = B;                           // q 是 B 链表的工作指针
    while (p && q)
        if (p->data == q->data) {           // 结点值相同
            p = p->next;
            q = q->next;
        }
        else {
            pre = pre->next;
            p = pre;                        // A 链表新的开始比较结点
            q = B;                          // q 从 B 链表第一个结点开始
        }
    if (q == NULL)                          // B 已经比较结束
        return 1;                           // 说明 B 是 A 的子序列
    else
        return 0;                           // B 不是 A 的子序列
}

// ---------- 测试辅助函数（不带头结点） ----------
LinkList CreateListNoHead(const ElemType a[], int n) {
    LNode *head = NULL, *r = NULL;
    for (int i = 0; i < n; i++) {
        LNode *s = (LNode *)malloc(sizeof(LNode));
        s->data = a[i];
        s->next = NULL;
        if (head == NULL) head = s;
        else r->next = s;
        r = s;
    }
    return head;
}

void PrintListNoHead(LinkList L) {
    cout << "[";
    for (LNode *p = L; p != NULL; p = p->next) {
        if (p != L) cout << ", ";
        cout << p->data;
    }
    cout << "]" << endl;
}

void DestroyListNoHead(LinkList &L) {
    LNode *p = L;
    while (p != NULL) {
        LNode *q = p->next;
        free(p);
        p = q;
    }
    L = NULL;
}

int main() {
    ElemType a[] = {1, 2, 3, 4, 5, 6};
    LinkList A = CreateListNoHead(a, 6);
    cout << "序列 A：";
    PrintListNoHead(A);

    ElemType b1[] = {3, 4, 5};
    LinkList B1 = CreateListNoHead(b1, 3);
    cout << "B1 = ";
    PrintListNoHead(B1);
    cout << "  Pattern(A, B1) = " << Pattern(A, B1) << "（是 A 的连续子序列）" << endl;

    ElemType b2[] = {4, 5, 6};
    LinkList B2 = CreateListNoHead(b2, 3);
    cout << "B2 = ";
    PrintListNoHead(B2);
    cout << "  Pattern(A, B2) = " << Pattern(A, B2) << "（是 A 的连续子序列）" << endl;

    ElemType b3[] = {3, 5};
    LinkList B3 = CreateListNoHead(b3, 2);
    cout << "B3 = ";
    PrintListNoHead(B3);
    cout << "  Pattern(A, B3) = " << Pattern(A, B3) << "（不是 A 的连续子序列）" << endl;

    DestroyListNoHead(A);
    DestroyListNoHead(B1);
    DestroyListNoHead(B2);
    DestroyListNoHead(B3);
    return 0;
}
