// ============================================================
// 文件：3.1.2_SqStack_InitStack.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.1.2 栈的顺序存储结构（P65）
//       2. 顺序栈的基本操作 (1) 初始化
// 内容：顺序栈的初始化 InitStack（基于栈顶指针初始化为 -1 的约定）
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

void InitStack(SqStack &S) {
    S.top = -1;                     //初始化栈顶指针
}

int main() {
    SqStack S;
    S.top = 0;                      // 故意置为非初始值，验证 InitStack 的效果
    cout << "初始化前：S.top = " << S.top << endl;

    InitStack(S);

    cout << "初始化后：S.top = " << S.top << endl;
    cout << "此时栈空（S.top == -1）？" << (S.top == -1 ? "是" : "否") << endl;
    return 0;
}
