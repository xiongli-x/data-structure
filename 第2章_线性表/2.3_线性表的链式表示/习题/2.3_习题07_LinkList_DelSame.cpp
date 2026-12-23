// ============================================================
// 文件：2.3_习题07_LinkList_DelSame.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 07 题；答案见 2.3.8 答案与解析（P53）
// 内容：递增有序单链表中删除重复的元素
// 题目：在一个递增有序的单链表中，存在重复的元素。设计算法删除重复的元素，例如
//       （7, 10, 21, 30, 42, 42, 42, 51, 70）将变为（7, 10, 21, 30, 42, 51, 70）。
// 算法思想：题中链表是有序表，因此所有相同值域的结点都是相邻的。用 p 扫描递增单链表
//           L，若结点的值域等于其后继结点的值域，则删除后者，否则 p 移向下一个结点。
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

void Del_Same(LinkList &L) {
    LNode *p = L->next, *q;                 // p 为扫描工作指针
    if (p == NULL)
        return;
    while (p->next != NULL) {
        q = p->next;                        // q 指向 *p 的后继结点
        if (p->data == q->data) {           // 找到重复值的结点
            p->next = q->next;              // 释放 *q 结点
            free(q);                        // 释放相同元素值的结点
        }
        else
            p = p->next;
    }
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
    ElemType a[] = {7, 10, 21, 30, 42, 42, 42, 51, 70};
    LinkList L = CreateList(a, 9);
    cout << "原链表：";
    PrintList(L);

    Del_Same(L);
    cout << "删除重复元素后：";
    PrintList(L);

    DestroyList(L);
    return 0;
}
