// ============================================================
// 文件：2.3.2_LinkList_ListDelete.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.2 单链表上基本操作的实现（P34）
// 内容：删除单链表第 i 个数据结点 ListDelete（带头结点）
// 说明：先检查 i 的合法性，然后找到第 i-1 个结点（前驱 *p），其直接后继 *q 为被删结点；
//       先将 *p 的 next 指向 *q 的后继结点，再释放 *q 的存储空间，用引用参数 e 返回其值。
// 时间复杂度：O(n)（主要耗时也在查找操作上）
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode{          //定义单链表结点类型
    ElemType data;             //数据域
    struct LNode *next;        //指针域
}LNode, *LinkList;

bool ListDelete(LinkList &L,int i,ElemType &e){
    LNode *p=L;                //指针 p 指向当前扫描到的结点
    int j=0;                   //记录当前结点的位序，头结点是第 0 个结点
    while(p->next!=NULL&&j<i-1){//循环找到第 i-1 个结点
        p=p->next;
        j++;
    }
    if(p->next==NULL||j>i-1)   //i 值不合法
        return false;
    LNode *q=p->next;          //令 q 指向被删除结点
    e=q->data;                 //用 e 返回元素的值
    p->next=q->next;           //将 *q 结点从链中“断开”
    free(q);                   //释放结点的存储空间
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
    cout << "删除前链表：";
    PrintList(L);

    ElemType e;
    if (ListDelete(L, 2, e)) {
        cout << "删除第 2 个结点成功，被删元素 e = " << e << endl;
        cout << "删除后链表：";
        PrintList(L);
    } else {
        cout << "删除第 2 个结点失败" << endl;
    }

    cout << "删除第 9 个结点："
         << (ListDelete(L, 9, e) ? "成功" : "失败（i 值不合法）") << endl;
    cout << "删除第 5 个结点（当前表长为 4）："
         << (ListDelete(L, 5, e) ? "成功" : "失败（i 值不合法）") << endl;

    while (L != NULL) {
        LNode *t = L;
        L = L->next;
        free(t);
    }
    return 0;
}
