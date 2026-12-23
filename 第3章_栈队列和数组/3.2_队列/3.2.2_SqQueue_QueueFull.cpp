// ============================================================
// 文件：3.2.2_SqQueue_QueueFull.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.2 队列的顺序存储结构（P77）
// 内容：循环队列（牺牲一个存储单元）的判队满条件
// 说明：教材正文给出队满条件：(Q.rear+1)%MaxSize==Q.front，
//       即队尾指针的下一个位置是队首时认为队满（此时实际存放 MaxSize-1 个元素）。
//       本文件按该条件补全为可调用的判满函数 QueueFull。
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

bool QueueFull(SqQueue Q){
    if((Q.rear+1)%MaxSize==Q.front) //队满条件
        return true;
    return false;
}

int main() {
    SqQueue Q;
    InitQueue(Q);
    cout << "空队列：front = 0，rear = 0，QueueFull = "
         << (QueueFull(Q) ? "true" : "false") << endl;

    // 连续入队 48 个元素：rear 移到 48，此时仍不满
    for (int i = 0; i < 48; i++)
        Q.rear = (Q.rear + 1) % MaxSize;
    cout << "入队 48 个元素后：front = " << Q.front << "，rear = " << Q.rear
         << "，QueueFull = " << (QueueFull(Q) ? "true" : "false") << endl;

    // 再入队 1 个元素（共 MaxSize-1 = 49 个）：rear 移到 49，下一个位置即 front，队满
    Q.rear = (Q.rear + 1) % MaxSize;
    cout << "入队 " << MaxSize - 1 << " 个元素后：front = " << Q.front
         << "，rear = " << Q.rear << "，QueueFull = "
         << (QueueFull(Q) ? "true" : "false") << endl;

    // 环形意义下的队满：front = 10，rear = 9
    Q.front = 10;
    Q.rear = 9;
    cout << "当 front = 10，rear = 9 时：(rear+1)%MaxSize = "
         << (Q.rear + 1) % MaxSize << "，QueueFull = "
         << (QueueFull(Q) ? "true" : "false") << endl;
    return 0;
}
