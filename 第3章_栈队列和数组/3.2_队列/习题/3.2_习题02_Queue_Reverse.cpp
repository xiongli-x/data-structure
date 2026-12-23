// ============================================================
// 文件：3.2_习题02_Queue_Reverse.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.5 本节试题精选
//      二、综合应用题 第 02 题；答案见 3.2.6 答案与解析（P88）
// 题目：Q 是一个队列，S 是一个空栈，实现将队列中的元素逆置的算法。
// 算法思想：队列中的一系列操作不可能将其中的元素逆置，而栈可以将入栈的元素逆序
//           提取出来。所以先让队列中的元素逐个出队、入栈，全部入栈后再逐个出栈、
//           入队，即可实现队列中元素的逆置。
// 时间复杂度：O(n)    空间复杂度：O(n)
// 注：教材 P88 代码函数体内使用临时变量 x 但未声明，已补充 ElemType x;
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50

// 顺序栈
typedef struct{
    ElemType data[MaxSize];
    int top;
}Stack;

void InitStack(Stack &S){
    S.top=-1;
}

bool StackEmpty(Stack S){
    return S.top==-1;
}

void Push(Stack &S,ElemType x){
    S.data[++S.top]=x;
}

void Pop(Stack &S,ElemType &x){
    x=S.data[S.top--];
}

// 循环队列（牺牲一个存储单元）
typedef struct{
    ElemType data[MaxSize];
    int front,rear;
}Queue;

void InitQueue(Queue &Q){
    Q.front=Q.rear=0;
}

bool QueueEmpty(Queue Q){
    return Q.front==Q.rear;
}

void EnQueue(Queue &Q,ElemType x){
    if((Q.rear+1)%MaxSize==Q.front)
        return;
    Q.data[Q.rear]=x;
    Q.rear=(Q.rear+1)%MaxSize;
}

ElemType DeQueue(Queue &Q){
    ElemType x=Q.data[Q.front];
    Q.front=(Q.front+1)%MaxSize;
    return x;
}

void Inverser(Stack &S,Queue &Q){
    //本算法实现将队列中的元素逆置
    ElemType x;                             // 注：教材未声明临时变量 x，已补
    while(!QueueEmpty(Q)){
        x=DeQueue(Q);                       //队列中全部元素依次出队
        Push(S,x);                          //元素依次入栈
    }
    while(!StackEmpty(S)){
        Pop(S,x);                           //栈中全部元素依次出栈
        EnQueue(Q,x);                       //再入队
    }
}

void PrintQueue(Queue Q){
    cout << "[";
    bool first = true;
    while (!QueueEmpty(Q)) {
        if (!first) cout << ", ";
        cout << DeQueue(Q);
        first = false;
    }
    cout << "]";
}

int main() {
    Queue Q;
    Stack S;
    InitQueue(Q);
    InitStack(S);

    for (int i = 1; i <= 6; i++)
        EnQueue(Q, i * 10);

    cout << "逆置前队列：";
    PrintQueue(Q);
    cout << endl;

    Inverser(S, Q);

    cout << "逆置后队列：";
    PrintQueue(Q);
    cout << endl;
    cout << "逆置后栈是否为空：" << (StackEmpty(S) ? "是" : "否") << endl;
    return 0;
}
