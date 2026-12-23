// ============================================================
// 文件：2.3.1_LinkList_NodeDefine.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.1 单链表的定义（P31）
// 内容：单链表结点类型 LNode 与单链表类型 LinkList 的定义
// 说明：LNode 为单链表结点结构体，data 为数据域，next 为指针域（存续后继结点的地址）；
//       LinkList 为指向 LNode 的指针类型，通常用来标识一个单链表（头指针）。
// 时间复杂度：—   空间复杂度：—
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;   // 教材用 ElemType 泛指元素类型，这里取 int

typedef struct LNode{          //定义单链表结点类型
    ElemType data;             //数据域
    struct LNode *next;        //指针域
}LNode, *LinkList;

int main() {
    // 用 LNode 申请 3 个结点，LinkList 类型的头指针 L 指向第一个结点
    LinkList L = NULL;
    LNode *r = NULL;
    for (int i = 1; i <= 3; i++) {
        LNode *s = (LNode*)malloc(sizeof(LNode));
        s->data = i * 10;
        s->next = NULL;
        if (L == NULL)
            L = s;                 // 第一个结点，头指针 L 指向它
        else
            r->next = s;           // 其余结点接在表尾
        r = s;
    }

    cout << "单链表 L：";
    for (LNode *p = L; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;

    cout << "表尾结点的 next 是否为 NULL：" << (r->next == NULL ? "是" : "否") << endl;

    while (L != NULL) {            // 释放结点
        LNode *t = L;
        L = L->next;
        free(t);
    }
    return 0;
}
