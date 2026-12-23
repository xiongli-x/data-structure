// ============================================================
// 文件：3.2.3_LinkQueue_GetHead.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.1 队列的基本概念（P76）
//       3.2.3 队列的链式存储结构（P79-P80）
// 内容：带头结点链式队列的取队头操作 GetHead
// 说明：教材在 3.2.1 给出基本操作 GetHead(Q,x)：读队首元素但不出队，
//       若队列 Q 非空，将队首元素赋值给 x；3.2.3 的代码框采用带头结点的
//       链式队列，队空条件为 Q.front==Q.rear，队首元素存放在
//       Q.front->next->data 中。教材未给出 GetHead 的代码框，此处按上述
//       约定补全为可运行函数。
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

bool GetHead(LinkQueue Q,ElemType &x){
    if(Q.front==Q.rear)        //队空则返回 false
        return false;
    x=Q.front->next->data;     //读队首结点数据，不出队
    return true;
}

int main() {
    LinkQueue Q;
    InitQueue(Q);

    ElemType x = -1;
    cout << "空队取队头：" << (GetHead(Q, x) ? "成功" : "失败（队空）") << endl;

    EnQueue(Q, 10);
    EnQueue(Q, 20);
    EnQueue(Q, 30);             //队列：10 20 30

    bool ok = GetHead(Q, x);
    cout << "队列（10 20 30）取队头：" << (ok ? "成功" : "失败")
         << "，x = " << x << endl;
    GetHead(Q, x);
    cout << "再次取队头后 x = " << x
         << "，队首结点仍为 " << Q.front->next->data << "（未出队）" << endl;

    // 释放所有结点（含头结点）
    LinkNode *p = Q.front;
    while (p != NULL) {
        LinkNode *t = p;
        p = p->next;
        free(t);
    }
    return 0;
}
