// ============================================================
// 文件：3.1.2_SqStack_GetTop.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.1.2 栈的顺序存储结构（P66）
//       2. 顺序栈的基本操作 (5) 读栈顶元素
// 内容：顺序栈的读栈顶元素操作 GetTop
// 说明：栈空（S.top == -1）时报错返回 false；否则将栈顶元素赋给 x 并返回 true。
//       该操作不改变栈的状态，栈顶元素依然保留在栈中。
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

bool GetTop(SqStack S, ElemType &x) {
    if (S.top == -1)                //栈空，报错
        return false;
    x = S.data[S.top];              //x 记录栈顶元素
    return true;
}

int main() {
    SqStack S;
    S.top = -1;
    ElemType init[] = {10, 20, 30};
    for (int i = 0; i < 3; i++)
        S.data[++S.top] = init[i];  //栈顶元素为 30，top = 2

    ElemType x;
    if (GetTop(S, x)) {
        cout << "栈顶元素：" << x << "（读后 top 仍为 " << S.top << "）" << endl;
    }

    // 连续读两次，验证 GetTop 不改变栈的状态
    ElemType y;
    GetTop(S, y);
    cout << "再次读栈顶：" << y << "，top 仍为 " << S.top << endl;

    // 空栈时读栈顶应报错
    SqStack empty;
    empty.top = -1;
    cout << "空栈 GetTop：" << (GetTop(empty, x) ? "成功" : "失败（栈空）") << endl;
    return 0;
}
