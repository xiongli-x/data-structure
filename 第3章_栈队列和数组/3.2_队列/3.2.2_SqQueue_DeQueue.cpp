// ============================================================
// 文件：3.2.2_SqQueue_DeQueue.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.2 队列的顺序存储结构（P78-P79）
// 内容：循环队列（牺牲一个存储单元）的出队操作 DeQueue
// 说明：队非空时，取出队首元素赋给 x，再将队首指针加 1 取模；
//       若 Q.rear==Q.front 则队空，报错返回 false。
//       注：教材 P78-P79 该代码跨页排印，已合并为一个函数。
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

bool DeQueue(SqQueue &Q,ElemType &x){
    if(Q.rear==Q.front)             //队空则报错
        return false;
    x=Q.data[Q.front];
    Q.front=(Q.front+1)%MaxSize;    //队首指针加1取模
    return true;
}

int main() {
    SqQueue Q;
    InitQueue(Q);
    for (int i = 1; i <= 3; i++)
        EnQueue(Q, i * 10);         //队列：10 20 30

    cout << "队列（10 20 30）依次出队：";
    ElemType x;
    while (DeQueue(Q, x))
        cout << x << " ";
    cout << endl;
    cout << "全部出队后：front = " << Q.front << "，rear = " << Q.rear << endl;
    cout << "空队再出队：" << (DeQueue(Q, x) ? "成功" : "失败（队空）") << endl;
    return 0;
}
