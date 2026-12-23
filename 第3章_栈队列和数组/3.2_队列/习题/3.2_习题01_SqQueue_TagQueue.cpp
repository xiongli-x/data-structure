// ============================================================
// 文件：3.2_习题01_SqQueue_TagQueue.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.5 本节试题精选
//      二、综合应用题 第 01 题；答案见 3.2.6 答案与解析（P87-P88）
// 题目：若希望循环队列中的元素都能得到利用，则需设置一个标志域 tag，并以 tag 的值
//       为 0 或 1 来区分队首指针 front 和队尾指针 rear 相同时的队列状态是“空”还是
//       “满”。试编写与此结构相应的入队和出队算法。
// 算法思想：在循环队列的类型结构中增设整型变量 tag，入队时置 tag 为 1，出队时置 tag
//           为 0（因为只有入队操作可能导致队满，也只有出队操作可能导致队空）。
//           队列 Q 初始时置 tag=0、front=rear=0。则：
//           队空条件：Q.front==Q.rear 且 Q.tag==0；
//           队满条件：Q.front==Q.rear 且 Q.tag==1。
// 时间复杂度：O(1)    空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50

typedef struct{
    ElemType data[MaxSize];     //用数组存放队列元素
    int front,rear;             //队首指针和队尾指针
    int tag;                    //标志域：0 表示可能队空，1 表示可能队满
}SqQueue;

// 1）设“tag”法的循环队列入队算法
int EnQueue1(SqQueue &Q,ElemType x){
    if(Q.front==Q.rear&&Q.tag==1)
        return 0;               //两个条件都满足时则队满
    Q.data[Q.rear]=x;
    Q.rear=(Q.rear+1)%MaxSize;
    Q.tag=1;                    //可能队满
    return 1;
}

// 2）设“tag”法的循环队列出队算法
int DeQueue1(SqQueue &Q,ElemType &x){
    if(Q.front==Q.rear&&Q.tag==0)
        return 0;               //两个条件都满足时则队空
    x=Q.data[Q.front];
    Q.front=(Q.front+1)%MaxSize;
    Q.tag=0;                    //可能队空
    return 1;
}

int main() {
    SqQueue Q;
    Q.front = Q.rear = 0;       //队列 Q 初始时，置 tag=0、front=rear=0
    Q.tag = 0;

    // 连续入队 MaxSize 个元素：牺牲标志域后全部存储单元都能得到利用
    int ok = 1;
    for (int i = 1; i <= MaxSize; i++) {
        if (!EnQueue1(Q, i))
            ok = 0;
    }
    cout << "连续入队 " << MaxSize << " 个元素是否全部成功："
         << (ok ? "是" : "否") << endl;
    cout << "队满时：front = " << Q.front << "，rear = " << Q.rear
         << "，tag = " << Q.tag << "（front==rear 且 tag==1，队满）" << endl;
    cout << "队满后再入队 999：" << (EnQueue1(Q, 999) ? "成功" : "失败（队满）") << endl;

    // 连续出队 MaxSize 个元素，检查顺序为 1, 2, ..., MaxSize
    cout << "依次出队：";
    ElemType x;
    bool order = true;
    for (int i = 1; i <= MaxSize; i++) {
        if (!DeQueue1(Q, x) || x != i)
            order = false;
        cout << x << " ";
    }
    cout << endl;
    cout << "出队顺序与入队顺序一致（先进先出）：" << (order ? "是" : "否") << endl;
    cout << "队空时：front = " << Q.front << "，rear = " << Q.rear
         << "，tag = " << Q.tag << "（front==rear 且 tag==0，队空）" << endl;
    cout << "队空后再出队：" << (DeQueue1(Q, x) ? "成功" : "失败（队空）") << endl;

    // 回绕后再入队，验证标志域能正确区分队空与队满
    EnQueue1(Q, 7);             // front=0, rear=1, tag=1（非满，front!=rear）
    cout << "空队入队 7 后：front = " << Q.front << "，rear = " << Q.rear
         << "，tag = " << Q.tag << "，再入队 8："
         << (EnQueue1(Q, 8) ? "成功" : "失败") << endl;
    DeQueue1(Q, x);
    cout << "出队得到 " << x << "，剩余元素个数可由 (rear+MaxSize-front)%MaxSize = "
         << (Q.rear + MaxSize - Q.front) % MaxSize << " 计算" << endl;
    return 0;
}
