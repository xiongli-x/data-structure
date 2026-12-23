// ============================================================
// 文件：3.1.3_LinkStack_BasicOps.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.1.3 栈的链式存储结构（P66）
// 说明：教材 P66 只给出了链栈的类型定义（LiStack），并说明“本节所述实现基于不带头
//       结点的设计”，未列出具体操作代码。本文件按原整理稿（5.LinkStack.cpp）的思路
//       补充完整的链栈基本操作（不带头结点）：初始化、判空、入栈、出栈、取栈顶。
// 内容：链栈（不带头结点）+ 基本操作
// 时间复杂度：入栈、出栈、取栈顶、判空均为 O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

// 教材 P66 的类型定义（LiStack 为链栈结点类型）
typedef struct LinkNode {
    ElemType data;                  // 数据域
    struct LinkNode *next;          // 指针域
} LiStack;                          // 链栈类型定义

// 初始化链栈：不带头结点，栈空时栈顶指针为 NULL
bool InitStack(LiStack *&S) {
    S = NULL;
    return true;
}

// 判空
bool StackEmpty(LiStack *S) {
    return S == NULL;
}

// 入栈：新结点插入表头，成为新的栈顶
bool Push(LiStack *&S, ElemType x) {
    LiStack *p = (LiStack *)malloc(sizeof(LiStack));
    if (p == NULL)
        return false;
    p->data = x;
    p->next = S;                    // 新结点指向原栈顶
    S = p;                          // 栈顶指针指向新结点
    return true;
}

// 出栈：删除栈顶结点，并用引用参数 x 返回栈顶元素
bool Pop(LiStack *&S, ElemType &x) {
    if (S == NULL)                  // 栈空
        return false;
    LiStack *p = S;                 // p 指向栈顶结点
    x = S->data;
    S = S->next;                    // 栈顶指针下移
    free(p);                        // 释放原栈顶结点
    return true;
}

// 取栈顶元素（不修改栈）
bool GetTop(LiStack *S, ElemType &x) {
    if (S == NULL)
        return false;
    x = S->data;
    return true;
}

int main() {
    LiStack *S;
    InitStack(S);
    cout << "初始化后栈空？" << (StackEmpty(S) ? "是" : "否") << endl;

    for (int i = 1; i <= 5; i++)    // 依次入栈 1 2 3 4 5
        Push(S, i * 10);

    ElemType x;
    GetTop(S, x);
    cout << "入栈 10 20 30 40 50 后，栈顶元素 = " << x << endl;

    cout << "依次出栈：";
    while (Pop(S, x))
        cout << x << " ";
    cout << endl;

    cout << "全部出栈后栈空？" << (StackEmpty(S) ? "是" : "否") << endl;
    return 0;
}
