// ============================================================
// 文件：3.2.3_LinkQueue_QueueEmpty.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.3 队列的链式存储结构（P79-P80）
// 内容：带头结点链式队列的判队空操作 QueueEmpty
// 说明：带头结点时，若 Q.front==Q.rear（二者都指向头结点），则链式队列为空。
//       注：教材 P79-P80 该代码跨页排印，已合并为一个函数。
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

bool QueueEmpty(LinkQueue Q){
    if(Q.front==Q.rear)         //判空条件
        return true;
    else
        return false;
}

int main() {
    LinkQueue Q;
    InitQueue(Q);

    cout << "刚初始化的空队列，QueueEmpty = " << (QueueEmpty(Q) ? "true" : "false") << endl;

    // 在队尾插入一个结点 10，队尾指针后移，队列非空
    LinkNode *s = (LinkNode *)malloc(sizeof(LinkNode));
    s->data = 10;
    s->next = NULL;
    Q.rear->next = s;
    Q.rear = s;
    cout << "入队 10 后：front = " << Q.front << "，rear = " << Q.rear
         << "，QueueEmpty = " << (QueueEmpty(Q) ? "true" : "false") << endl;

    // 释放结点
    free(s);
    free(Q.front);
    return 0;
}
