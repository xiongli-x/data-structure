// ============================================================
// 文件：3.2.3_LinkQueue_InitQueue.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.3 队列的链式存储结构（P79）
// 内容：带头结点链式队列的初始化操作 InitQueue
// 说明：申请一个头结点，使队首指针和队尾指针均指向该头结点，并将头结点指针域置空。
// 时间复杂度：O(1)   空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LinkNode{        //链式队列结点
    ElemType data;
    struct LinkNode *next;
}LinkNode;

typedef struct{                 //链式队列
    LinkNode *front,*rear;      //队列的队头和队尾指针
}LinkQueue;

void InitQueue(LinkQueue &Q){                                     //初始化带头结点的链式队列
    Q.front=Q.rear=(LinkNode*)malloc(sizeof(LinkNode));          //建立头结点
    Q.front->next=NULL;                                          //初始为空
}

int main() {
    LinkQueue Q;
    InitQueue(Q);

    cout << "初始化后：front = " << Q.front << "，rear = " << Q.rear << endl;
    cout << "front 与 rear 指向同一个头结点：" << (Q.front == Q.rear ? "是" : "否") << endl;
    cout << "头结点的 next 是否为 NULL：" << (Q.front->next == NULL ? "是" : "否") << endl;
    cout << "队列为空：" << (Q.front == Q.rear ? "是" : "否") << endl;

    free(Q.front);              //释放头结点
    Q.front = Q.rear = NULL;
    return 0;
}
