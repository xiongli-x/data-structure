// ============================================================
// 文件：2.3.2_LinkList_DeleteNode_O1.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.2 单链表上基本操作的实现（P34）
//       扩展：删除给定结点 *p
// 内容：删除给定结点 *p 的 O(1) 技巧
// 说明：常规方法需要从头遍历找到 *p 的前驱，时间复杂度为 O(n)。若允许修改结点内容，
//       可将 *p 的后继结点的数据复制到 *p 中，然后删除其后继结点。
//       该方法的局限性在于不能用于删除尾结点（因其无后继）。
// 时间复杂度：O(1)   空间复杂度：O(1)
// 注：教材片段是“已知 *p 有后继”的写法；为保证函数对尾结点/空指针安全，
//     外层加了 if (p == NULL || p->next == NULL) return false;，核心 4 行语句原样保留。
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode{          //定义单链表结点类型
    ElemType data;             //数据域
    struct LNode *next;        //指针域
}LNode, *LinkList;

// 删除给定结点 *p（O(1) 技巧，不能用于尾结点）
bool DeleteNode(LNode *p) {
    if (p == NULL || p->next == NULL)   //*p 为空或是尾结点（无后继）时该技巧失效
        return false;
    LNode *q=p->next;          //令 q 指向*p 的后继结点
    p->data=p->next->data;     //用后继结点的数据域覆盖
    p->next=q->next;           //将*q 结点从链中“断开”
    free(q);                   //释放后继结点的存储空间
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

    // 删除给定结点 *p（值为 30 的结点，有后继 40，满足技巧要求）
    LNode *p = L->next->next->next;
    cout << "给定结点 *p 的 data = " << p->data << "，执行 DeleteNode(p)：" 
         << (DeleteNode(p) ? "成功" : "失败") << endl;
    cout << "删除后链表：";
    PrintList(L);

    // 尝试删除尾结点（值为 50 的结点）：无后继，该技巧失效
    LNode *tail = r;
    cout << "尝试删除尾结点 50：" << (DeleteNode(tail) ? "成功" : "失败（尾结点无后继，技巧失效）") << endl;
    cout << "链表保持不变：";
    PrintList(L);

    while (L != NULL) {
        LNode *t = L;
        L = L->next;
        free(t);
    }
    return 0;
}
