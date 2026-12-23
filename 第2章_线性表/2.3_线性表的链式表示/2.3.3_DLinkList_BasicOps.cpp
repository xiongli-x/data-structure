// ============================================================
// 文件：2.3.3_DLinkList_BasicOps.cpp
// 来源：用户原整理稿 3.DLinkList.cpp 的补充与修正；对应王道《2027年数据结构考研复习指导》
//       第2章 2.3.3 双链表（P36-P37）
// 内容：双链表（带头结点）基本操作：初始化 InitList、判空 Empty、后插 InsertNextDNode、
//       删除后继 DeleteNextDNode，并做遍历演示
// 说明：补充并修正原整理稿；初始化/后插/删除后继的教材写法见 2.3.3
//       原稿存在的问题及修正：
//       ① InitList 中 if(L=NULL) 误用赋值，应为 L==NULL；并补充头结点 L->prior=NULL 初始化；
//       ② Empty 中 if(L->next=NULL) 误用赋值，应为 L->next==NULL；
//       ③ DeleteNextDNode 原为 (DNode *p, DNode *q)，函数体内又用 DNode *p=q->next 覆盖形参、
//          缺少 return，已修正为只传入 *p、删除 *p 的后继结点，并补 return true/false；
//       ④ 后插/删除时对 p->next（q->next）为空（即表尾）的情况补充判空，避免解引用空指针。
// 时间复杂度：初始化/判空/后插/删除后继 O(1)；遍历 O(n)   空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

#define ElemType int

typedef struct DNode{
    ElemType data;
    struct DNode *prior, *next;
}DNode, *DLinkList;

// 初始化（带头结点）
bool InitList(DLinkList& L) {
    L=(DNode*)malloc(sizeof(DNode));
    if(L==NULL)
        return false;
    L->prior=NULL;
    L->next=NULL;
    return true;
}

// 判空
bool Empty(DLinkList L)
{
    if(L->next==NULL)
        return true;
    else
        return false;
}

// 在结点 *p 之后插入结点 *s
bool InsertNextDNode(DNode *p,DNode *s){
    if(p==NULL||s==NULL)
        return false;
    s->next=p->next;
    if(p->next!=NULL)
        p->next->prior=s;
    s->prior=p;
    p->next=s;
    return true;
}

// 删除结点 *p 的后继结点
bool DeleteNextDNode(DNode *p){
    if(p==NULL)
        return false;
    DNode *q=p->next;              // q 为 *p 的后继结点
    if(q==NULL)
        return false;              // *p 没有后继
    p->next=q->next;
    if(q->next!=NULL)              // *q 不是最后一个结点时
        q->next->prior=p;
    free(q);
    return true;
}

// —— 测试辅助函数：正向输出双链表 ——
void PrintDList(DLinkList L) {
    for (DNode *p = L->next; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;
}

int main() {
    DLinkList L;
    cout << "InitList：" << (InitList(L) ? "成功" : "失败") << endl;
    cout << "初始化后是否为空表：" << (Empty(L) ? "是" : "否") << endl;
    cout << "头结点 prior/next 是否均为 NULL："
         << ((L->prior == NULL && L->next == NULL) ? "是" : "否") << endl;

    // 依次在表尾插入 10、20、30（维护尾指针，在尾结点之后后插）
    DNode *tail = L;
    for (int i = 1; i <= 3; i++) {
        DNode *s = (DNode*)malloc(sizeof(DNode));
        s->data = i * 10;
        s->prior = NULL;
        s->next = NULL;
        InsertNextDNode(tail, s);
        tail = s;
    }
    cout << "尾插 10 20 30 后的双链表：";
    PrintDList(L);
    cout << "此时是否为空表：" << (Empty(L) ? "是" : "否") << endl;

    // 在结点 20 之后插入 25（后插）
    DNode *s25 = (DNode*)malloc(sizeof(DNode));
    s25->data = 25;
    s25->prior = NULL;
    s25->next = NULL;
    InsertNextDNode(L->next->next, s25);
    cout << "在 20 之后插入 25：";
    PrintDList(L);

    // 逆向遍历校验 prior 指针
    cout << "逆向遍历：";
    for (DNode *p = tail; p != L; p = p->prior)
        cout << p->data << " ";
    cout << endl;

    // 删除头结点的后继（结点 10）
    DeleteNextDNode(L);
    cout << "删除头结点的后继（10）后：";
    PrintDList(L);

    // 删除结点 20 的后继（结点 25）
    DeleteNextDNode(L->next);
    cout << "删除结点 20 的后继（25）后：";
    PrintDList(L);

    // 删除尾结点 30 的后继：没有后继，返回 false
    cout << "删除尾结点 30 的后继："
         << (DeleteNextDNode(L->next->next) ? "成功" : "失败（没有后继）") << endl;

    // 释放整个链表（含头结点）
    DNode *p = L;
    while (p != NULL) {
        DNode *t = p;
        p = p->next;
        free(t);
    }
    cout << "链表已释放" << endl;
    return 0;
}
