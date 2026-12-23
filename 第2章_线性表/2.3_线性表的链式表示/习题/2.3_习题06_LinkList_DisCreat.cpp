// ============================================================
// 文件：2.3_习题06_LinkList_DisCreat.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 06 题；答案见 2.3.8 答案与解析（P53）
// 内容：将带头结点的单链表 C 拆分为两个线性表 A、B（A 为奇数号结点，B 为偶数号结点）
// 题目：设 C = {a1, b1, a2, b2, ..., am, bm} 为线性表，采用带头结点的单链表存放，
//       设计一个就地算法，将其拆分为两个线性表，使得 A = {a1, a2, ..., am}，
//       B = {bm, ..., b2, b1}。
// 算法思想：循环遍历链表 C，采用尾插法将一个结点插入表 A，这个结点为奇数号结点，这样
//           建立的表 A 与原来的结点顺序相同；采用头插法将下一结点插入表 B，这个结点为
//           偶数号结点，这样建立的表 B 与原来的结点顺序正好相反。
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

LinkList DisCreat_2(LinkList &A) {
    LinkList B = (LinkList)malloc(sizeof(LNode));   // 创建 B 表表头
    B->next = NULL;                                 // B 表的初始化
    LNode *p = A->next, *q;                         // p 为工作指针
    LNode *ra = A;                                  // ra 始终指向 A 的尾结点
    while (p != NULL) {
        ra->next = p; ra = p;                       // 将 *p 链到 A 的表尾
        p = p->next;
        if (p != NULL) {
            q = p->next;                            // 头插后，*p 将断链，因此用 q 记忆 *p 的后继
            p->next = B->next;                      // 将 *p 插入到 B 的前端
            B->next = p;
            p = q;
        }
    }
    ra->next = NULL;                                // A 尾结点的 next 域置空
    return B;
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
    ElemType a[] = {1, 2, 3, 4, 5, 6, 7};
    LinkList A = CreateList(a, 7);
    cout << "原链表 C：";
    PrintList(A);

    LinkList B = DisCreat_2(A);
    cout << "拆分后 A（奇数号结点，尾插保持原序）：";
    PrintList(A);
    cout << "拆分后 B（偶数号结点，头插逆序）：";
    PrintList(B);

    DestroyList(A);
    DestroyList(B);
    return 0;
}
