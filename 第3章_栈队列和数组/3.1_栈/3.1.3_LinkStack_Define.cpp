// ============================================================
// 文件：3.1.3_LinkStack_Define.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.1.3 栈的链式存储结构（P66）
// 内容：链栈的结点类型定义 LiStack
// 说明：采用链式存储的栈称为链栈。通常使用单链表实现链栈，所有操作均在链表的
//       表头进行；此处约定链栈不带头结点，栈顶指针 Lhead 直接指向栈顶元素。
//       教材 P66 本节只给出类型定义，未给出基本操作代码（正文说明其入栈、出栈
//       与单链表表头操作类似）。
// 注：教材 P66 代码框中类型定义写作 Elemtype，P65 各函数中写作 ElemType，此处统一为 ElemType。
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

typedef struct LinkNode {
    ElemType data;                  //数据域
    struct LinkNode *next;          //指针域
} LiStack;                          //链栈类型定义

int main() {
    // 按教材约定（不带头结点，Lhead 直接指向栈顶元素）手工构造链栈：栈顶 30 -> 20 -> 10
    LinkNode *Lhead = NULL;
    ElemType init[] = {10, 20, 30};             // 依次入栈 10、20、30
    for (int i = 0; i < 3; i++) {
        LinkNode *p = new LinkNode;
        p->data = init[i];
        p->next = Lhead;                        // 新结点插在表头，成为新的栈顶
        Lhead = p;
    }

    cout << "链栈从栈顶到栈底的元素：";
    for (LinkNode *p = Lhead; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;
    cout << "栈顶元素（Lhead->data）：" << Lhead->data << endl;

    // 释放链栈
    while (Lhead != NULL) {
        LinkNode *p = Lhead;
        Lhead = Lhead->next;
        delete p;
    }
    cout << "链栈已释放，Lhead = " << (Lhead == NULL ? "NULL" : "非空") << endl;
    return 0;
}
