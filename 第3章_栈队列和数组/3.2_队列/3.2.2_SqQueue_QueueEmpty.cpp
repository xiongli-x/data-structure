// ============================================================
// 文件：3.2.2_SqQueue_QueueEmpty.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.2 队列的顺序存储结构（P78）
// 内容：循环队列的判队空操作 QueueEmpty
// 说明：队空条件为 Q.rear==Q.front，满足则返回 true，否则返回 false。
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

bool QueueEmpty(SqQueue Q){
    if(Q.rear==Q.front)             //队空条件
        return true;
    else
        return false;
}

int main() {
    SqQueue Q;
    InitQueue(Q);

    cout << "刚初始化的空队列，QueueEmpty = " << (QueueEmpty(Q) ? "true" : "false") << endl;

    // 放入一个元素（10），此时 rear 后移，队列非空
    Q.data[Q.rear] = 10;
    Q.rear = (Q.rear + 1) % MaxSize;
    cout << "放入元素 10 后：front = " << Q.front << "，rear = " << Q.rear << endl;
    cout << "此时 QueueEmpty = " << (QueueEmpty(Q) ? "true" : "false") << endl;

    // 将该元素取出（队首指针后移），队列重新变空
    Q.front = (Q.front + 1) % MaxSize;
    cout << "取出元素 10 后：front = " << Q.front << "，rear = " << Q.rear << endl;
    cout << "此时 QueueEmpty = " << (QueueEmpty(Q) ? "true" : "false") << endl;
    return 0;
}
