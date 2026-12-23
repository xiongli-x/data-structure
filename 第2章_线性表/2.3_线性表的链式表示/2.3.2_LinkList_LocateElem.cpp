// ============================================================
// 文件：2.3.2_LinkList_LocateElem.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.2 单链表上基本操作的实现（P32-P33）
// 内容：按值查找结点 LocateElem
// 说明：从单链表的第一个数据结点开始，依次比较各结点的数据域，若等于给定值 e，
//       则返回该结点指针；否则返回 NULL。时间复杂度 O(n)。
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode{          //定义单链表结点类型
    ElemType data;             //数据域
    struct LNode *next;        //指针域
}LNode, *LinkList;

LNode *LocateElem(LinkList L,ElemType e){
    LNode *p=L->next;
    while(p!=NULL&&p->data!=e)   //从第一个结点开始查找数据域为 e 的结点
        p=p->next;
    return p;                    //找到后返回该结点指针，否则返回 NULL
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

    cout << "单链表：10 20 30 40 50" << endl;
    ElemType key[3] = {30, 50, 99};
    for (int k = 0; k < 3; k++) {
        LNode *p = LocateElem(L, key[k]);
        if (p != NULL)
            cout << "查找 " << key[k] << "：找到，p->data = " << p->data << endl;
        else
            cout << "查找 " << key[k] << "：未找到，返回 NULL" << endl;
    }

    while (L != NULL) {
        LNode *t = L;
        L = L->next;
        free(t);
    }
    return 0;
}
