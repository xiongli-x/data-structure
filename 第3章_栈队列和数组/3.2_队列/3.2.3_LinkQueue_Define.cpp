// ============================================================
// 文件：3.2.3_LinkQueue_Define.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.3 队列的链式存储结构（P79）
// 内容：链式队列结点 LinkNode 与链式队列 LinkQueue 的类型定义
// 说明：链式队列本质上是同时带有队首指针 front 和队尾指针 rear 的单链表。
//       教材后续基本操作均针对"带头结点的链式队列"实现。
// 时间复杂度：—   空间复杂度：—
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;   // 教材用 ElemType 泛指元素类型，这里取 int

typedef struct LinkNode{        //链式队列结点
    ElemType data;
    struct LinkNode *next;
}LinkNode;

typedef struct{                 //链式队列
    LinkNode *front,*rear;      //队列的队头和队尾指针
}LinkQueue;

int main() {
    // 构造带头结点的链式队列：front 和 rear 都指向头结点
    LinkQueue Q;
    Q.front = Q.rear = (LinkNode *)malloc(sizeof(LinkNode));
    Q.front->next = NULL;

    cout << "链式队列初始状态：" << endl;
    cout << "  front == rear（队空）：" << (Q.front == Q.rear ? "是" : "否") << endl;
    cout << "  头结点的 next 为 NULL：" << (Q.front->next == NULL ? "是" : "否") << endl;

    // 在队尾插入一个元素 10，front 仍指向头结点，rear 指向队尾结点
    LinkNode *s = (LinkNode *)malloc(sizeof(LinkNode));
    s->data = 10;
    s->next = NULL;
    Q.rear->next = s;
    Q.rear = s;
    cout << "入队 10 后：队尾结点数据 = " << Q.rear->data
         << "，队首结点（头结点之后）数据 = " << Q.front->next->data << endl;

    free(s);
    free(Q.front);
    return 0;
}
