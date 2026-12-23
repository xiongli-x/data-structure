// ============================================================
// 文件：3.1.2_SqStack_StackEmpty.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.1.2 栈的顺序存储结构（P65）
//       2. 顺序栈的基本操作 (2) 判栈空
// 内容：顺序栈的判空操作 StackEmpty
// 说明：栈空条件为 S.top == -1，栈空返回 true，否则返回 false。
// 时间复杂度：O(1)   空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50                  //定义栈中元素的最大个数
typedef struct {
    ElemType data[MaxSize];         //存放栈中元素
    int top;                        //栈顶指针
} SqStack;

bool StackEmpty(SqStack S) {
    if (S.top == -1)                //栈空
        return true;
    else                            //不空
        return false;
}

int main() {
    // 情形 1：空栈
    SqStack S1;
    S1.top = -1;
    cout << "空栈（top = -1）：StackEmpty = " << (StackEmpty(S1) ? "true" : "false") << endl;

    // 情形 2：压入一个元素后栈不空
    SqStack S2;
    S2.top = -1;
    S2.data[++S2.top] = 10;
    S2.data[++S2.top] = 20;
    cout << "栈内有 2 个元素（top = " << S2.top << "）：StackEmpty = "
         << (StackEmpty(S2) ? "true" : "false") << endl;
    return 0;
}
