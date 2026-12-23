// ============================================================
// 文件：2.3.2_LinkList_GetElem.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.2 单链表上基本操作的实现（P32）
// 内容：按序号查找结点 GetElem（返回第 i 个结点的指针）
// 说明：从单链表的第一个数据结点开始，沿 next 指针逐个查找，返回第 i 个结点的指针；
//       若 i 超出表长，则返回 NULL。时间复杂度 O(n)。
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode{          //定义单链表结点类型
    ElemType data;             //数据域
    struct LNode *next;        //指针域
}LNode, *LinkList;

LNode *GetElem(LinkList L,int i){
    LNode *p=L;                //指针 p 指向当前扫描结点
    int j=0;                   //j 记录当前位序，头结点为第 0 个结点
    while(p!=NULL&&j<i){       //循环找到第 i 个结点
        p=p->next;
        j++;
    }
    return p;                  //返回第 i 个结点的指针或 NULL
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

    cout << "单链表：10 20 30 40 50（表长 5）" << endl;
    for (int i = 1; i <= 6; i++) {
        LNode *p = GetElem(L, i);
        if (p != NULL)
            cout << "GetElem(L, " << i << ") -> data = " << p->data << endl;
        else
            cout << "GetElem(L, " << i << ") -> NULL（i 超出表长）" << endl;
    }

    while (L != NULL) {
        LNode *t = L;
        L = L->next;
        free(t);
    }
    return 0;
}
