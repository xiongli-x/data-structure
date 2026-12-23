// ============================================================
// 文件：2.3.3_DLinkList_DeleteNextDNode.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.3 双链表 2. 双链表的删除操作（P37）
// 内容：删除双链表中结点 *p 的后继结点 *q（教材 3 行步骤①~② + free）
// 说明：设 *q 为 *p 的后继结点，删除 *q 时先令 p->next 指向 q->next（图 2.11 步骤①），
//       再令 q->next->prior 指向 p（图 2.11 步骤②），最后释放 *q 的存储空间。
// 时间复杂度：O(1)   空间复杂度：O(1)
// 注：教材 3 行片段按图 2.11（a,b,c 三个结点，q 有后继 c）给出；若 *q 是尾结点，
//     步骤② q->next->prior=p 会访问空指针，需改为 if (q->next != NULL) q->next->prior=p;
//     （完整判空写法见 2.3.3_DLinkList_BasicOps.cpp）。本文件演示删除非尾结点。
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct DNode{          //定义双链表结点类型
    ElemType data;             //数据域
    struct DNode *prior,*next; //前驱和后继指针
}DNode,*DLinkList;

// 删除双链表中结点 *p 的后继结点 *q（教材 P37 代码片段）
bool DeleteNextDNode(DNode *p) {
    if (p == NULL || p->next == NULL)   // *p 为空或没有后继，无需删除
        return false;
    DNode *q = p->next;    //q 为被删结点（*p 的后继）
    p->next=q->next;       //图 2.11 中步骤①
    q->next->prior=p;      //图 2.11 中步骤②
    free(q);               //释放结点空间
    return true;
}

// —— 测试辅助函数：正向输出双链表 ——
void PrintDList(DLinkList L) {
    for (DNode *p = L->next; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;
}

int main() {
    // 构造带头结点的双链表：头结点 <-> 10 <-> 20 <-> 30
    DLinkList L = (DNode*)malloc(sizeof(DNode));
    L->prior = NULL; L->next = NULL;
    DNode *a = (DNode*)malloc(sizeof(DNode)); a->data = 10;
    DNode *b = (DNode*)malloc(sizeof(DNode)); b->data = 20;
    DNode *c = (DNode*)malloc(sizeof(DNode)); c->data = 30;
    a->prior = L; a->next = b;
    b->prior = a; b->next = c;
    c->prior = b; c->next = NULL;
    L->next = a;

    cout << "删除前：";
    PrintDList(L);

    // 删除结点 10 的后继结点（即结点 20，它还有后继 30，满足片段要求）
    DNode *p = a;
    if (DeleteNextDNode(p))
        cout << "删除 10 的后继结点 20 后：";
    PrintDList(L);

    cout << "校验指针：10 的后继为 " << p->next->data
         << "，其 prior 指回 10：" << (p->next->prior == p ? "是" : "否") << endl;
    cout << "逆向遍历：";
    for (DNode *q = c; q != L; q = q->prior)
        cout << q->data << " ";
    cout << endl;

    // 释放整个链表（头结点 <-> 10 <-> 30）
    DNode *q = L;
    while (q != NULL) {
        DNode *t = q;
        q = q->next;
        free(t);
    }
    return 0;
}
