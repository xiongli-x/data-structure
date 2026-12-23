// ============================================================
// 文件：3.2.2_SqQueue_QueueLength.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.2 队列的顺序存储结构（P77）
// 内容：循环队列求队列长度（队列中元素个数）QueueLength
// 说明：教材正文给出：队列中元素个数 = (Q.rear+MaxSize-Q.front)%MaxSize。
//       入队操作指针均按顺时针方向移动，可利用该式直接计算队列长度。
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

int QueueLength(SqQueue Q){
    return (Q.rear+MaxSize-Q.front)%MaxSize;  //队列中元素个数
}

int main() {
    SqQueue Q;
    InitQueue(Q);
    cout << "空队列长度：" << QueueLength(Q) << endl;

    for (int i = 1; i <= 5; i++)
        EnQueue(Q, i * 10);
    cout << "入队 5 个元素后：front = " << Q.front << "，rear = " << Q.rear
         << "，队列长度 = " << QueueLength(Q) << endl;

    ElemType x;
    DeQueue(Q, x);
    DeQueue(Q, x);
    cout << "出队 2 个元素后：front = " << Q.front << "，rear = " << Q.rear
         << "，队列长度 = " << QueueLength(Q) << endl;

    // rear 越过数组末尾回绕的情形：front = 48，rear = 2
    Q.front = 48;
    Q.rear = 2;
    cout << "当 front = 48，rear = 2（回绕）时，队列长度 = " << QueueLength(Q) << endl;
    return 0;
}
