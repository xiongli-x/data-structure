// ============================================================
// 文件：2.3.2_LinkList_Length.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.2 单链表上基本操作的实现（P32）
// 内容：求单链表的表长 Length
// 说明：求表长是统计单链表中数据结点的个数（不包括头结点）。从第一个数据结点开始依次遍历，
//       每访问一个结点，计数加 1，直到遇到 NULL。这里按带头结点给出。
// 时间复杂度：O(n)   空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode{          //定义单链表结点类型
    ElemType data;             //数据域
    struct LNode *next;        //指针域
}LNode, *LinkList;

int Length(LinkList L){
    int len=0;                 //计数变量，初始为 0
    LNode *p=L;
    while(p->next!=NULL){
        p=p->next;
        len++;                 //每访问一个结点，计数加 1
    }
    return len;
}

int main() {
    // 构造带头结点的单链表：头结点 -> 10 20 30 40 50
    LinkList L = (LNode*)malloc(sizeof(LNode));
    L->next = NULL;
    LNode *r = L;
    for (int i = 1; i <= 5; i++) {
        LNode *s = (LNode*)malloc(sizeof(LNode));
        s->data = i * 10;
        s->next = NULL;
        r->next = s;
        r = s;
    }

    cout << "带头结点的单链表：";
    for (LNode *p = L->next; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;
    cout << "表长 Length(L) = " << Length(L) << "（不含头结点）" << endl;

    // 释放数据结点，只留头结点，即空表
    LNode *p = L->next;
    while (p != NULL) {
        LNode *t = p;
        p = p->next;
        free(t);
    }
    L->next = NULL;
    cout << "置为空表后 Length(L) = " << Length(L) << endl;

    free(L);
    return 0;
}
