// ============================================================
// 文件：2.3_习题14_LinkList_Converse.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 14 题；答案见 2.3.8 答案与解析（P57）
// 内容：不带头结点单链表上的序列循环右移 k 个位置（Converse）
// 题目：设将 n（n>1）个整数存放到不带头结点的单链表 L 中，设计算法将 L 中保存的序列
//       循环右移 k（0<k<n）个位置。例如，若 k=1，则将链表 {0, 1, 2, 3} 变为 {3, 0, 1, 2}。
// 算法思想：首先遍历链表计算表长 n，并找到链表的尾结点，将其与首结点相连，得到一个
//           循环单链表。然后，找到新链表的尾结点，它为原链表的第 n-k 个结点，令 L 指向
//           新表尾结点的下一个结点，并将环断开，得到新链表。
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

LNode *Converse(LNode *L, int k) {
    int n = 1;                              // n 用来保存链表的长度
    LNode *p = L;                           // p 为工作指针
    while (p->next != NULL) {               // 计算链表的长度
        p = p->next;
        n++;
    }                                       // 循环执行后，p 指向链表尾结点
    p->next = L;                            // 将链表连成一个环
    for (int i = 1; i <= n - k; i++)        // 寻找链表的第 n-k 个结点
        p = p->next;
    L = p->next;                            // 令 L 指向新链表尾结点的下一个结点
    p->next = NULL;                         // 将环断开
    return L;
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
    ElemType a1[] = {0, 1, 2, 3};
    LinkList L1 = CreateListNoHead(a1, 4);
    cout << "原链表：";
    PrintListNoHead(L1);
    L1 = Converse(L1, 1);
    cout << "循环右移 1 位后：";
    PrintListNoHead(L1);                    // 3, 0, 1, 2
    DestroyListNoHead(L1);

    ElemType a2[] = {1, 2, 3, 4, 5};
    LinkList L2 = CreateListNoHead(a2, 5);
    cout << "原链表：";
    PrintListNoHead(L2);
    L2 = Converse(L2, 2);
    cout << "循环右移 2 位后：";
    PrintListNoHead(L2);                    // 4, 5, 1, 2, 3
    DestroyListNoHead(L2);
    return 0;
}
