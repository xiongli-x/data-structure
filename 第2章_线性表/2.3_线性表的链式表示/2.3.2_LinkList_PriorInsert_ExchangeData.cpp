// ============================================================
// 文件：2.3.2_LinkList_PriorInsert_ExchangeData.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.2 单链表上基本操作的实现（P33）
//       扩展：对某个结点进行前插操作
// 内容：对给定结点 *p 进行前插（交换数据域的技巧）
// 说明：前插操作是指在某结点前插入一个新结点，与后插操作相反。若仅知道给定结点 *p，
//       可采用另一种技巧（适用于数据可复制的情况）：将新结点 *s 插入目标结点 *p 之后，
//       再交换 *p 与 *s 的数据域。这种技巧逻辑上等价于前插，时间复杂度为 O(1)。
// 时间复杂度：O(1)   空间复杂度：O(1)
// 注：教材片段中用到的 temp 未声明类型，这里补上 ElemType temp;，核心语句与注释保持原样。
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode{          //定义单链表结点类型
    ElemType data;             //数据域
    struct LNode *next;        //指针域
}LNode, *LinkList;

// 在结点 *p 之前插入新结点 *s（教材 P33 扩展代码片段）
void InsertPriorNode(LNode *p, LNode *s) {
    ElemType temp;
    s->next=p->next;       //修改指针域，不能颠倒
    p->next=s;
    temp=p->data;          //交换数据域部分
    p->data=s->data;
    s->data=temp;
}

// —— 测试辅助函数：输出单链表 ——
void PrintList(LinkList L) {
    for (LNode *p = L->next; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;
}

int main() {
    // 构造带头结点的单链表：头结点 -> 10 20 30 40
    LinkList L = (LNode*)malloc(sizeof(LNode));
    L->next = NULL;
    LNode *r = L;
    for (int i = 1; i <= 4; i++) {
        LNode *s = (LNode*)malloc(sizeof(LNode));
        s->data = i * 10;
        s->next = NULL;
        r->next = s;
        r = s;
    }
    cout << "原链表：";
    PrintList(L);

    // 取值为 30 的结点作为目标结点 *p（它有后继结点 40，满足技巧要求）
    LNode *p = L->next->next->next;
    // 新结点 *s，值为 25，要把它“前插”到 *p 之前
    LNode *s = (LNode*)malloc(sizeof(LNode));
    s->data = 25;
    s->next = NULL;

    InsertPriorNode(p, s);

    cout << "在结点 30 之前插入 25（交换数据域）后：";
    PrintList(L);
    cout << "结点 p 的 data = " << p->data << "，结点 s 的 data = " << s->data << endl;

    while (L != NULL) {
        LNode *t = L;
        L = L->next;
        free(t);
    }
    return 0;
}
