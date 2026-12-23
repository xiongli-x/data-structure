// ============================================================
// 文件：3.1.2_SqStack_Push.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.1.2 栈的顺序存储结构（P65）
//       2. 顺序栈的基本操作 (3) 入栈
// 内容：顺序栈的入栈操作 Push
// 说明：栈满（S.top == MaxSize-1）时报错返回 false；否则先将栈顶指针加 1，
//       再将新元素 x 存入栈顶，返回 true。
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

bool Push(SqStack &S, ElemType x) {
    if (S.top == MaxSize - 1)       //栈满，报错
        return false;
    S.data[++S.top] = x;            //指针先加 1，再入栈
    return true;
}

int main() {
    SqStack S;
    S.top = -1;

    ElemType init[] = {10, 20, 30};
    for (int i = 0; i < 3; i++) {
        bool ok = Push(S, init[i]);
        cout << "Push(" << init[i] << ") " << (ok ? "成功" : "失败")
             << "，此时 top = " << S.top << endl;
    }

    cout << "从栈底到栈顶：";
    for (int i = 0; i <= S.top; i++)
        cout << S.data[i] << " ";
    cout << endl;

    // 边界测试：把栈填满后再入栈
    for (int v = 40; S.top < MaxSize - 1; v++)
        Push(S, v);
    cout << "填满后 top = " << S.top << "，栈顶元素 = " << S.data[S.top] << endl;
    cout << "满栈时再 Push(999)：" << (Push(S, 999) ? "成功" : "失败（栈满）") << endl;
    return 0;
}
