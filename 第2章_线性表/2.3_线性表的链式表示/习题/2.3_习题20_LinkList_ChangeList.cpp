// ============================================================
// 文件：2.3_习题20_LinkList_ChangeList.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 20 题（2019 统考真题）；答案见 2.3.8 答案与解析（P61-P62）
// 内容：带头结点单链表（NODE 结构，next 域）重新排列为 L' = (a1, an, a2, an-1, a3, an-2, ...)
// 题目：设线性表 L = (a1, a2, a3, ..., an-2, an-1, an) 采用带头结点的单链表保存，链表
//       中的结点定义如下：
//           typedef struct node { int data; struct node *next; } NODE;
//       请设计一个空间复杂度为 O(1) 且时间上尽可能高效的算法，重新排列 L 中的各结点，
//       得到线性表 L' = (a1, an, a2, an-1, a3, an-2, ...)。
// 算法思想：先找出链表 L 的中间结点：设置两个指针 p 和 q，指针 p 每次走一步，指针 q
//           每次走两步，当指针 q 到达链尾时，指针 p 正好在链表的中间结点；然后将 L 的
//           后半段结点原地逆置；最后从单链表前后两段中依次各取一个结点，按要求重排。
// 时间复杂度：O(n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef struct node {
    int data;
    struct node *next;
} NODE;

void change_list(NODE *h) {
    NODE *p, *q, *r, *s;
    p = q = h;
    while (q->next != NULL) {               // 寻找中间结点
        p = p->next;                        // p 走一步
        q = q->next;
        if (q->next != NULL) q = q->next;   // q 走两步
    }
    q = p->next;                            // p 所指结点为中间结点，q 为后半段链表的首结点
    p->next = NULL;
    while (q != NULL) {                     // 将链表后半段逆置
        r = q->next;
        q->next = p->next;
        p->next = q;
        q = r;
    }
    s = h->next;                            // s 指向前半段的第一个数据结点，即插入点
    q = p->next;                            // q 指向后半段的第一个数据结点
    p->next = NULL;
    while (q != NULL) {                     // 将链表后半段的结点插入到指定位置
        r = q->next;                        // r 指向后半段的下一个结点
        q->next = s->next;                  // 将 q 所指结点插入到 s 所指结点之后
        s->next = q;
        s = q->next;                        // s 指向前半段的下一个插入点
        q = r;
    }
}

// ---------- 测试辅助函数 ----------
NODE *CreateList(const int a[], int n) {    // 建立带头结点的单链表
    NODE *h = (NODE *)malloc(sizeof(NODE));
    h->data = 0;
    h->next = NULL;
    NODE *r = h;
    for (int i = 0; i < n; i++) {
        NODE *s = (NODE *)malloc(sizeof(NODE));
        s->data = a[i];
        s->next = NULL;
        r->next = s;
        r = s;
    }
    return h;
}

void PrintList(NODE *h) {
    cout << "(";
    for (NODE *p = h->next; p != NULL; p = p->next) {
        if (p != h->next) cout << ", ";
        cout << p->data;
    }
    cout << ")" << endl;
}

void DestroyList(NODE *&h) {
    NODE *p = h;
    while (p != NULL) {
        NODE *q = p->next;
        free(p);
        p = q;
    }
    h = NULL;
}

int main() {
    int a1[] = {1, 2, 3, 4, 5, 6, 7, 8};
    NODE *L1 = CreateList(a1, 8);
    cout << "原链表 L：";
    PrintList(L1);
    change_list(L1);
    cout << "重排后 L'：";
    PrintList(L1);                          // (1, 8, 2, 7, 3, 6, 4, 5)
    DestroyList(L1);

    int a2[] = {1, 2, 3, 4, 5, 6};
    NODE *L2 = CreateList(a2, 6);
    cout << "原链表 L：";
    PrintList(L2);
    change_list(L2);
    cout << "重排后 L'：";
    PrintList(L2);                          // (1, 6, 2, 5, 3, 4)
    DestroyList(L2);
    return 0;
}
