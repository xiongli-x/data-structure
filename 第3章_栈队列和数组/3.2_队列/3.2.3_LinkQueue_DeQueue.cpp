// ============================================================
// 文件：3.2.3_LinkQueue_DeQueue.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.3 队列的链式存储结构（P80）
// 内容：带头结点链式队列的出队操作 DeQueue
// 说明：若队空（Q.front==Q.rear）则返回 false；否则取出队首结点（头结点之后的
//       第一个结点）的数据，将其从链表上摘下并释放；若原队列中只有一个结点，
//       删除后需令 Q.rear=Q.front，使队列恢复为空。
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

bool DeQueue(LinkQueue &Q,ElemType &x){
    if(Q.front==Q.rear)
        return false;          //空队
    LinkNode *p=Q.front->next;
    x=p->data;
    Q.front->next=p->next;
    if(Q.rear==p)
        Q.rear=Q.front;        //若原队列中只有一个结点，删除后变空
    free(p);
    return true;
}

int main() {
    LinkQueue Q;
    InitQueue(Q);

    ElemType x = -1;
    cout << "空队出队：" << (DeQueue(Q, x) ? "成功" : "失败（队空）") << endl;

    EnQueue(Q, 10);
    EnQueue(Q, 20);
    EnQueue(Q, 30);

    cout << "队列（10 20 30）依次出队：";
    while (DeQueue(Q, x))
        cout << x << " ";
    cout << endl;
    cout << "全部出队后：front == rear（队空）："
         << (Q.front == Q.rear ? "是" : "否") << endl;

    // 只有一个结点的情形：出队后 rear 应回到 front，队列变空
    EnQueue(Q, 99);
    DeQueue(Q, x);
    cout << "单结点队列出队 " << x << " 后：front == rear（队空）："
         << (Q.front == Q.rear ? "是" : "否") << endl;

    free(Q.front);              //释放头结点
    return 0;
}
