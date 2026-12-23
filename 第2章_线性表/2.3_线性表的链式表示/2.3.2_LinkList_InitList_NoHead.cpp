// ============================================================
// 文件：2.3.2_LinkList_InitList_NoHead.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.2 单链表上基本操作的实现（P32）
// 内容：不带头结点的单链表初始化 InitList
// 说明：不带头结点的单链表初始化时，只需将头指针 L 初始化为 NULL。
// 时间复杂度：O(1)   空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode{          //定义单链表结点类型
    ElemType data;             //数据域
    struct LNode *next;        //指针域
}LNode, *LinkList;

bool InitList(LinkList &L){            //不带头结点的单链表初始化
    L=NULL;
    return true;
}

int main() {
    LinkList L;
    if (InitList(L))
        cout << "不带头结点的单链表初始化成功" << endl;
    cout << "L == NULL（空表）：" << (L == NULL ? "是" : "否") << endl;

    // 头指针 L 直接指向第一个数据结点
    LNode *a = (LNode*)malloc(sizeof(LNode));
    a->data = 10; a->next = NULL;
    L = a;
    LNode *b = (LNode*)malloc(sizeof(LNode));
    b->data = 20; b->next = NULL;
    a->next = b;

    cout << "插入 10、20 后遍历：";
    for (LNode *p = L; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;

    free(b); free(a);
    return 0;
}
