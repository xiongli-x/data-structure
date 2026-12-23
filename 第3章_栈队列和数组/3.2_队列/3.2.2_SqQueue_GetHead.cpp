// ============================================================
// 文件：3.2.2_SqQueue_GetHead.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.1 队列的基本概念（P76）
//       3.2.2 队列的顺序存储结构（P77-P78）
// 内容：循环队列的读队头操作 GetHead
// 说明：教材在 3.2.1 给出基本操作 GetHead(Q,x)：读队首元素但不出队，
//       若队列 Q 非空，将队首元素赋值给 x；3.2.2 给出队空条件 Q.front==Q.rear，
//       教材未给出代码框，此处按循环队列"牺牲一个存储单元"的约定补全为可运行函数。
// 时间复杂度：O(1)   空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50

typedef struct{
    ElemType data[MaxSize];         //用数组存放队列元素
    int front,rear;                 //队首指针和队尾指针
}SqQueue;

void InitQueue(SqQueue &Q){
    Q.rear=Q.front=0;               //初始化队首、队尾指针
}

bool EnQueue(SqQueue &Q,ElemType x){
    if((Q.rear+1)%MaxSize==Q.front) //队满则报错
        return false;
    Q.data[Q.rear]=x;
    Q.rear=(Q.rear+1)%MaxSize;      //队尾指针加1取模
    return true;
}

bool GetHead(SqQueue Q,ElemType &x){
    if(Q.rear==Q.front)             //队空则返回 false
        return false;
    x=Q.data[Q.front];              //读队首元素，队首指针不变
    return true;
}

int main() {
    SqQueue Q;
    InitQueue(Q);

    ElemType x = -1;
    cout << "空队取队头：" << (GetHead(Q, x) ? "成功" : "失败（队空）") << endl;

    EnQueue(Q, 10);
    EnQueue(Q, 20);
    EnQueue(Q, 30);                 //队列：10 20 30

    bool ok = GetHead(Q, x);
    cout << "队列（10 20 30）取队头：" << (ok ? "成功" : "失败")
         << "，x = " << x << endl;
    GetHead(Q, x);
    cout << "再次取队头后 x = " << x
         << "，front 仍为 " << Q.front << "（队首元素未出队）" << endl;
    return 0;
}
