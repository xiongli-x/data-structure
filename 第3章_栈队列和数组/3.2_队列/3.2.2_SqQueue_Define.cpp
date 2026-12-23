// ============================================================
// 文件：3.2.2_SqQueue_Define.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.2.2 队列的顺序存储结构（P77）
// 内容：循环队列的类型定义 SqQueue
// 说明：队列的顺序存储类型。初始状态 Q.front=Q.rear=0；
//       牺牲一个存储单元时，队空条件 Q.front==Q.rear，
//       队满条件 (Q.rear+1)%MaxSize==Q.front。
// 时间复杂度：—   空间复杂度：—
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;   // 教材用 ElemType 泛指元素类型，这里取 int

#define MaxSize 50                  //定义队列中元素的最大个数

typedef struct{
    ElemType data[MaxSize];         //用数组存放队列元素
    int front,rear;                 //队首指针和队尾指针
}SqQueue;

int main() {
    SqQueue Q;
    Q.front = Q.rear = 0;           //初始状态：队首、队尾指针均为 0

    cout << "循环队列 MaxSize = " << MaxSize << endl;
    cout << "初始状态：front = " << Q.front << "，rear = " << Q.rear << endl;
    cout << "此时 Q.front == Q.rear，队列为空（牺牲一个存储单元，最多存放 "
         << MaxSize - 1 << " 个元素）" << endl;

    // 顺序放入 3 个元素，观察 front、rear 的变化
    for (int i = 1; i <= 3; i++) {
        Q.data[Q.rear] = i * 10;
        Q.rear = (Q.rear + 1) % MaxSize;
    }
    cout << "依次放入 10、20、30 后：front = " << Q.front << "，rear = " << Q.rear << endl;
    cout << "队首元素为 " << Q.data[Q.front] << endl;
    return 0;
}
