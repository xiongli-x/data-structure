// ============================================================
// 文件：2.3.3_DLinkList_NodeDefine.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.3 双链表（P36）
// 内容：双链表结点类型 DNode 与双链表类型 DLinkList 的定义
// 说明：双链表每个结点包含两个指针 prior 和 next，分别指向其前驱和直接后继。
//       头结点的 prior 为 NULL，尾结点的 next 也为 NULL。
// 时间复杂度：—   空间复杂度：—
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;   // 教材用 ElemType 泛指元素类型，这里取 int

typedef struct DNode{          //定义双链表结点类型
    ElemType data;             //数据域
    struct DNode *prior,*next; //前驱和后继指针
}DNode,*DLinkList;

int main() {
    // 构造带头结点的双链表：头结点 <-> 10 <-> 20 <-> 30
    DLinkList L = (DNode*)malloc(sizeof(DNode));
    L->prior = NULL;           // 头结点的 prior 为 NULL
    L->next = NULL;
    DNode *r = L;
    for (int i = 1; i <= 3; i++) {
        DNode *s = (DNode*)malloc(sizeof(DNode));
        s->data = i * 10;
        s->prior = r;          // 前驱指针指向原表尾
        s->next = NULL;
        r->next = s;
        r = s;
    }

    cout << "正向遍历（沿 next）：";
    for (DNode *p = L->next; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;

    cout << "逆向遍历（沿 prior，从尾结点回到头结点为止）：";
    for (DNode *p = r; p != L; p = p->prior)
        cout << p->data << " ";
    cout << endl;

    cout << "头结点 prior 为 NULL：" << (L->prior == NULL ? "是" : "否")
         << "，尾结点 next 为 NULL：" << (r->next == NULL ? "是" : "否") << endl;

    DNode *p = L;
    while (p != NULL) {
        DNode *t = p;
        p = p->next;
        free(t);
    }
    return 0;
}
