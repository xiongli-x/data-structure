// ============================================================
// 文件：3.2.3_LinkQueue_EnQueue.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.3 队列的链式存储结构（P80）
// 内容：带头结点链式队列的入队操作 EnQueue
// 说明：创建一个新结点 s，将其插入链表尾部（接到 Q.rear 之后），
//       并令 Q.rear 指向该新结点。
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

void EnQueue(LinkQueue &Q,ElemType x){
    LinkNode *s=(LinkNode *)malloc(sizeof(LinkNode)); //创建新结点
    s->data=x;
    s->next=NULL;
    Q.rear->next=s;            //插入链尾
    Q.rear=s;                  //修改尾指针
}

int main() {
    LinkQueue Q;
    InitQueue(Q);

    EnQueue(Q, 10);
    EnQueue(Q, 20);
    EnQueue(Q, 30);

    cout << "依次入队 10、20、30 后，从队首到队尾遍历：";
    for (LinkNode *p = Q.front->next; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;
    cout << "队首元素：" << Q.front->next->data
         << "，队尾元素：" << Q.rear->data << endl;

    // 释放所有结点（含头结点）
    LinkNode *p = Q.front;
    while (p != NULL) {
        LinkNode *t = p;
        p = p->next;
        free(t);
    }
    return 0;
}
