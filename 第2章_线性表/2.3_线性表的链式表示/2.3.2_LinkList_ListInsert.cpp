// ============================================================
// 文件：2.3.2_LinkList_ListInsert.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.2 单链表上基本操作的实现（P33）
// 内容：单链表的插入结点操作 ListInsert（带头结点）
// 说明：将值为 e 的新结点插入到第 i 个位置（成为新的第 i 个数据结点）。
//       先检查 i 的合法性，然后找到第 i-1 个结点（前驱 *p），在其后插入新结点 *s：
//       先令 *s 的 next 指向 *p 的后继，再令 *p 的 next 指向 *s（两步顺序不可颠倒）。
// 时间复杂度：O(n)（主要开销在查找前驱）；已知给定结点时后插为 O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode{          //定义单链表结点类型
    ElemType data;             //数据域
    struct LNode *next;        //指针域
}LNode, *LinkList;

bool ListInsert(LinkList &L,int i,ElemType e){
    LNode *p=L;                //p 指向当前扫描结点
    int j=0;                   //j 记录当前位序，头结点为第 0 个结点
    while(p!=NULL&&j<i-1){     //循环找到第 i-1 个结点
        p=p->next;
        j++;
    }
    if(p==NULL)                //i 值不合法
        return false;
    LNode *s=(LNode*)malloc(sizeof(LNode));
    s->data=e;
    s->next=p->next;           //图 2.5 中操作步骤①
    p->next=s;                 //图 2.5 中操作步骤②
    return true;
}

// —— 测试辅助函数：输出单链表 ——
void PrintList(LinkList L) {
    for (LNode *p = L->next; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;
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
    cout << "原链表：";
    PrintList(L);

    if (ListInsert(L, 3, 99)) {
        cout << "在第 3 个位置插入 99 后：";
        PrintList(L);
    } else {
        cout << "在第 3 个位置插入 99 失败" << endl;
    }

    if (ListInsert(L, 1, 5)) {
        cout << "在第 1 个位置插入 5 后：";
        PrintList(L);
    } else {
        cout << "在第 1 个位置插入 5 失败" << endl;
    }

    cout << "在第 9 个位置插入 77："
         << (ListInsert(L, 9, 77) ? "成功" : "失败（i 值不合法）") << endl;
    cout << "最终链表：";
    PrintList(L);

    while (L != NULL) {
        LNode *t = L;
        L = L->next;
        free(t);
    }
    return 0;
}
