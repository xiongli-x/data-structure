// ============================================================
// 文件：3.2.2_SqQueue_InitQueue.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.2 队列的顺序存储结构（P78）
// 内容：循环队列的初始化操作 InitQueue
// 说明：构造一个空队列 Q，将队首指针和队尾指针均置为 0。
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

int main() {
    SqQueue Q;
    Q.front = 36;                   //故意放入任意初值，验证初始化会将其清零
    Q.rear = 17;

    InitQueue(Q);

    cout << "初始化后：front = " << Q.front << "，rear = " << Q.rear << endl;
    cout << "队列是否为空（front == rear）：" << (Q.front == Q.rear ? "是" : "否") << endl;
    return 0;
}
