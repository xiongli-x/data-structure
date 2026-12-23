// ============================================================
// 文件：2.3.2_LinkList_InitList_WithHead.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.2 单链表上基本操作的实现（P31-P32）
// 内容：带头结点的单链表初始化 InitList
// 说明：带头结点的单链表初始化时，需创建一个头结点，并令头指针 L 指向该头结点，
//       其 next 指针初始化为 NULL。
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

bool InitList(LinkList &L){            //带头结点的单链表初始化
    L=(LNode*)malloc(sizeof(LNode));   //创建头结点
    L->next=NULL;                      //头结点之后暂无数据结点
    return true;
}

int main() {
    LinkList L;
    if (InitList(L))
        cout << "带头结点的单链表初始化成功" << endl;
    else
        cout << "初始化失败" << endl;

    cout << "头指针 L 非空：" << (L != NULL ? "是" : "否") << endl;
    cout << "表为空（L->next == NULL）：" << (L->next == NULL ? "是" : "否") << endl;

    // 在头结点之后接上两个数据结点 10、20，验证初始化后的链表可用
    LNode *a = (LNode*)malloc(sizeof(LNode));
    a->data = 10; a->next = NULL;
    L->next = a;
    LNode *b = (LNode*)malloc(sizeof(LNode));
    b->data = 20; b->next = NULL;
    a->next = b;

    cout << "插入 10、20 后遍历：";
    for (LNode *p = L->next; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;

    free(b); free(a); free(L);
    return 0;
}
