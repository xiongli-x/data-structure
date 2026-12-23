// ============================================================
// 文件：3.2_习题03_Stack_TwoStackQueue.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.5 本节试题精选
//      二、综合应用题 第 03 题；答案见 3.2.6 答案与解析（P88-P89）
// 题目：利用两个栈 S1 和 S2 来模拟一个队列，已知栈的 4 个运算定义如下：
//       Push(S,x)；Pop(S,x)；StackEmpty(S)；StackOverflow(S)；
//       如何利用栈的运算来实现该队列的 3 个运算（形参由读者根据要求自己设计）？
//       Enqueue（将元素 x 入队）；Dequeue（出队，并将出队元素存储在 x 中）；
//       QueueEmpty（判断队列是否为空）。
// 算法思想：S1 用于入队，S2 用于出队。因为从栈中取出元素的顺序是原顺序的逆序，
//           所以必须先将 S1 中的所有元素全部出栈并压入 S2 中，再从 S2 出栈，
//           才能实现队列的先进先出；在执行出队操作前须判断 S2 是否为空。
//           仅当 S1 满且 S2 非空时队满；S1 和 S2 都为空时队列为空。
// 时间复杂度：入队、出队均摊 O(1)（单次出队最坏 O(n)）
// 空间复杂度：O(n)
// 注：教材 P88-P89 的 EnQueue、DeQueue 函数体内使用临时变量 x 但未声明，
//     已补充 ElemType x;；教材未限定栈的大小，为便于演示栈满与元素转移，这里取 MaxSize 4。
// ============================================================
#include <iostream>
#include <cstdio>
using namespace std;

typedef int ElemType;

#define MaxSize 4

// 栈的类型定义及 4 个基本运算
typedef struct{
    ElemType data[MaxSize];
    int top;
}Stack;

void InitStack(Stack &S){
    S.top=-1;
}

void Push(Stack &S,ElemType x){
    S.data[++S.top]=x;
}

void Pop(Stack &S,ElemType &x){
    x=S.data[S.top--];
}

bool StackEmpty(Stack S){
    return S.top==-1;
}

bool StackOverflow(Stack S){
    return S.top==MaxSize-1;
}

// 入队算法
int EnQueue(Stack &S1,Stack &S2,ElemType e){
    ElemType x;                         // 注：教材未声明临时变量 x，已补
    if(!StackOverflow(S1)){
        Push(S1,e);
        return 1;
    }
    if(StackOverflow(S1)&&!StackEmpty(S2)){
        printf("队列为满");
        return 0;
    }
    if(StackOverflow(S1)&&StackEmpty(S2)){
        while(!StackEmpty(S1)){
            Pop(S1,x);
            Push(S2,x);
        }
    }
    Push(S1,e);
    return 1;
}

// 出队算法
void DeQueue(Stack &S1,Stack &S2,ElemType &x){
    if(!StackEmpty(S2)){
        Pop(S2,x);
    }
    else if(StackEmpty(S1)){
        printf("队列为空");
    }
    else{
        while(!StackEmpty(S1)){
            Pop(S1,x);
            Push(S2,x);
        }
        Pop(S2,x);
    }
}

// 判断队列为空的算法
int QueueEmpty(Stack S1,Stack S2){
    if(StackEmpty(S1)&&StackEmpty(S2))
        return 1;
    else
        return 0;
}

int main() {
    Stack S1, S2;
    InitStack(S1);
    InitStack(S2);
    ElemType x;

    cout << "初始时 QueueEmpty = " << QueueEmpty(S1, S2) << endl;

    // 入队 1 2 3 4：S1 装满（容量 4）
    for (int i = 1; i <= 4; i++)
        cout << "入队 " << i << "：" << EnQueue(S1, S2, i) << endl;

    // 出队一个元素：S1 中元素全部转移到 S2 再从 S2 弹出，得到队首 1
    DeQueue(S1, S2, x);
    cout << "出队：" << x << endl;

    // 此时 S2 非空，S1 为空，可继续入队 5 6 7 8
    for (int i = 5; i <= 8; i++)
        cout << "入队 " << i << "：" << EnQueue(S1, S2, i) << endl;

    // S1 已满且 S2 非空，再入队 9 应报“队列为满”
    cout << "入队 9：";
    int r = EnQueue(S1, S2, 9);
    cout << "（返回值 " << r << "）" << endl;

    // 依次出队剩余元素，顺序应为 2 3 4 5 6 7 8
    cout << "依次出队：";
    while (QueueEmpty(S1, S2) == 0) {
        DeQueue(S1, S2, x);
        cout << x << " ";
    }
    cout << endl;
    cout << "此时 QueueEmpty = " << QueueEmpty(S1, S2) << endl;

    // 对空队列执行出队，应提示“队列为空”
    cout << "空队出队：";
    DeQueue(S1, S2, x);
    cout << endl;
    return 0;
}
