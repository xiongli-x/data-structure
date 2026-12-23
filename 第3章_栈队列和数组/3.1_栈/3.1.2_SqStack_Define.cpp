// ============================================================
// 文件：3.1.2_SqStack_Define.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.1.2 栈的顺序存储结构（P64）
// 内容：顺序栈的类型定义 SqStack
// 说明：采用顺序存储的栈称为顺序栈，利用一组地址连续的存储单元存放从栈底到
//       栈顶的数据元素，并附设一个整型指针 top 指示当前栈顶元素的位置。
//       栈顶指针 S.top 初始时设为 -1；栈空条件 S.top==-1；栈满条件 S.top==MaxSize-1。
// 注：教材 P64 类型定义中写作 Elemtype，P65 各函数中写作 ElemType，此处统一为 ElemType。
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50                  //定义栈中元素的最大个数
typedef struct {
    ElemType data[MaxSize];         //存放栈中元素
    int top;                        //栈顶指针
} SqStack;

int main() {
    // 按教材约定演示顺序栈的存储布局：S.top 初始为 -1，入栈后 top 指向栈顶元素
    SqStack S;
    S.top = -1;
    ElemType init[] = {10, 20, 30};
    for (int i = 0; i < 3; i++)
        S.data[++S.top] = init[i];  //指针先加 1，再入栈

    cout << "MaxSize = " << MaxSize << "，当前 top = " << S.top << endl;
    cout << "从栈底到栈顶的元素：";
    for (int i = 0; i <= S.top; i++)
        cout << S.data[i] << " ";
    cout << endl;
    cout << "栈顶元素：S.data[S.top] = " << S.data[S.top] << endl;
    cout << "当前栈空？" << (S.top == -1 ? "是" : "否") << "；栈满？"
         << (S.top == MaxSize - 1 ? "是" : "否") << endl;
    return 0;
}
