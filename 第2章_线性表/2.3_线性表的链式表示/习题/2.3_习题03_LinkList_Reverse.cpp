// ============================================================
// 文件：2.3_习题03_LinkList_Reverse.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 03 题；答案见 2.3.8 答案与解析（P51-P52）
// 内容：带头结点单链表的就地逆置（Reverse_1 头插法、Reverse_2 逐个指针反转）
// 题目：试编写算法将带头结点的单链表就地逆置，所谓“就地”是指辅助空间复杂度为 O(1)。
// 算法思想：解法1：将头结点摘下，然后从第一结点开始，依次插入到头结点的后面（头插法
//           建立单链表），直到最后一个结点为止，这样就实现了链表的逆置。
//           解法2：依次遍历，令 *p 结点的 next 域指向前驱结点（指针反转），处理第一个
//           结点时将其 next 域置为 NULL，处理完后令头结点的 next 指向最后一个结点。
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

// 解法1：头插法逆置
LinkList Reverse_1(LinkList L) {
    LNode *p, *r;                           // p 为工作指针，r 为 p 的后继，以防断链
    p = L->next;                            // 从第一个元素结点开始
    L->next = NULL;                         // 先将头结点 L 的 next 域置为 NULL
    while (p != NULL) {                     // 依次将元素结点摘下
        r = p->next;                        // 暂存 p 的后继
        p->next = L->next;                  // 将 p 结点插入到头结点之后
        L->next = p;
        p = r;
    }
    return L;
}

// 解法2：依次反转相邻结点的指针方向
LinkList Reverse_2(LinkList L) {
    LNode *pre, *p = L->next, *r = p->next;
    p->next = NULL;                         // 处理第一个结点
    while (r != NULL) {                     // r 为空，则说明 p 为最后一个结点
        pre = p;                            // 依次继续遍历
        p = r;
        r = r->next;
        p->next = pre;                      // 指针反转
    }
    L->next = p;                            // 处理最后一个结点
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
    ElemType a[] = {1, 2, 3, 4, 5};

    // 解法 1 测试
    LinkList L1 = CreateList(a, 5);
    cout << "解法1 逆置前：";
    PrintList(L1);
    L1 = Reverse_1(L1);
    cout << "解法1 逆置后：";
    PrintList(L1);
    DestroyList(L1);

    // 解法 2 测试
    LinkList L2 = CreateList(a, 5);
    cout << "解法2 逆置前：";
    PrintList(L2);
    L2 = Reverse_2(L2);
    cout << "解法2 逆置后：";
    PrintList(L2);
    DestroyList(L2);
    return 0;
}
