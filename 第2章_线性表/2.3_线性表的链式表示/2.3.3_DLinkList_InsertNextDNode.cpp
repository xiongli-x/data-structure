// ============================================================
// 文件：2.3.3_DLinkList_InsertNextDNode.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.3 双链表 1. 双链表的插入操作（P36）
// 内容：在双链表结点 *p 之后插入新结点 *s（教材 4 行步骤①~④）
// 说明：将结点 *s 插入到结点 *p 之后，指针变化如图 2.10。步骤①必须在步骤④之前，
//       否则 p->next 被覆盖后，无法访问原后继结点，导致指针丢失、插入失败。
//       其余步骤可在保证逻辑正确的前提下适当调整。
// 时间复杂度：O(1)   空间复杂度：O(1)
// 注：教材 4 行片段按图 2.10（p 的后继结点存在）给出；若 *p 是尾结点，步骤②
//     p->next->prior=s 会访问空指针，需要改为 if (p->next != NULL) p->next->prior=s;
//     本文件演示时取有后继的结点 *p。外层 if 判空是为补齐成可编译函数。
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct DNode{          //定义双链表结点类型
    ElemType data;             //数据域
    struct DNode *prior,*next; //前驱和后继指针
}DNode,*DLinkList;

// 在结点 *p 之后插入新结点 *s（教材 P36 代码片段）
bool InsertNextDNode(DNode *p, DNode *s) {
    if (p == NULL || s == NULL)   // 非法参数
        return false;
    s->next=p->next;       //① //将结点*s 插入到结点*p 之后
    p->next->prior=s;      //②
    s->prior=p;            //③
    p->next=s;             //④
    return true;
}

// —— 测试辅助函数：正向输出双链表 ——
void PrintDList(DLinkList L) {
    for (DNode *p = L->next; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;
}

int main() {
    // 构造带头结点的双链表：头结点 <-> 10 <-> 20
    DLinkList L = (DNode*)malloc(sizeof(DNode));
    L->prior = NULL; L->next = NULL;
    DNode *a = (DNode*)malloc(sizeof(DNode)); a->data = 10;
    DNode *b = (DNode*)malloc(sizeof(DNode)); b->data = 20;
    a->prior = L; a->next = b;
    b->prior = a; b->next = NULL;
    L->next = a;

    cout << "插入前：";
    PrintDList(L);

    // 在结点 *p（值为 10 的结点，有后继）之后插入新结点 *s（值为 15）
    DNode *p = a;
    DNode *s = (DNode*)malloc(sizeof(DNode));
    s->data = 15; s->prior = NULL; s->next = NULL;
    if (InsertNextDNode(p, s))
        cout << "在 10 之后插入 15：";
    PrintDList(L);

    cout << "校验指针：s->prior->data = " << s->prior->data
         << "，s->next->data = " << s->next->data
         << "，b->prior == s：" << (b->prior == s ? "是" : "否") << endl;

    // 逆向校验
    cout << "逆向遍历：";
    for (DNode *q = b; q != L; q = q->prior)
        cout << q->data << " ";
    cout << endl;

    DNode *q = L;
    while (q != NULL) {
        DNode *t = q;
        q = q->next;
        free(t);
    }
    return 0;
}
