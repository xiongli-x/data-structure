// ============================================================
// 文件：3.2.2_SqQueue_EnQueue.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.2 队列的顺序存储结构（P78）
// 内容：循环队列（牺牲一个存储单元）的入队操作 EnQueue
// 说明：队不满时，先将元素 x 存入队尾，再将队尾指针加 1 取模；
//       若 (Q.rear+1)%MaxSize==Q.front 则队满，报错返回 false。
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

int main() {
    SqQueue Q;
    InitQueue(Q);

    for (int i = 1; i <= 5; i++) {
        if (EnQueue(Q, i * 10))
            cout << "元素 " << i * 10 << " 入队成功" << endl;
    }
    cout << "入队 5 个元素后：front = " << Q.front << "，rear = " << Q.rear << endl;

    // 继续入队直至队满（最多存放 MaxSize-1 个元素）
    int cnt = 5;
    while (EnQueue(Q, cnt + 1))
        cnt++;
    cout << "队满时共有 " << cnt << " 个元素（MaxSize-1 = " << MaxSize - 1 << "）" << endl;
    cout << "此时 front = " << Q.front << "，rear = " << Q.rear << endl;
    cout << "队满后再入队 999：" << (EnQueue(Q, 999) ? "成功" : "失败（队满）") << endl;
    return 0;
}
