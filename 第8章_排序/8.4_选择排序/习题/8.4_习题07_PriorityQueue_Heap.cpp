// ============================================================
// 文件：8.4_习题07_PriorityQueue_Heap.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.4.3 本节试题精选
//      二、综合应用题 第 07 题；答案见 8.4.4 答案与解析（P362-P363）
// 题目：优先队列（Priority Queue）是一种数据结构，它类似于普通队列，但每个元素都有
//       一个优先级。元素在入队时会根据其优先级来排序，而不按照先入先出的顺序来排序。
//       每次从优先队列中出队时，出队的是优先级最高的元素，而不是最早进入队列的元素。
//       队列中的元素的数据结构定义为：
//           typedef struct {
//               int value;      // 元素的值
//               int priority;   // 元素的优先级，priority 越大，优先级越高
//           } PriorityQueueElement;
//       请设计一个优先队列，要求满足：① 初始时队列为空；② 入队时，不允许增加队列的
//       占用空间；③ 出队后，出队元素所占用的空间可重复使用，即整个队列所占用的空间不变；
//       ④ 入队操作和出队操作的时间复杂度始终保持为 O(log₂n)。请回答：
//       1) 该队列是应选择链式存储结构，还是应选择顺序存储结构？
//       2) 给出优先队列的数据结构的定义。
//       3) 用伪代码给出入队操作和出队操作的基本过程（关键之处可用文字描述）。
// 算法思想：（1）题目要求整个队列所占用的空间不变，入队和出队的时间复杂度始终保持为
//           O(log₂n)，则应采用顺序存储结构，即用数组实现大根堆（priority 越大优先级越高）。
//           （2）用数组存放堆元素，并用 size 记录当前堆中元素的数量。
//           （3）入队：把新元素添加到堆的末尾，自下而上（向上）调整堆；
//               出队：取走堆顶元素（优先级最高），把堆的最后一个元素放到堆顶，
//               再自上而下（向下）调整堆。
// 说明：教材答案给出的结构体定义与 enqueue / dequeue 函数框架为原样，函数体内为中文
//       伪代码（"队列已满，无法入队""将新元素添加到堆的末尾""向上调整堆"等）。本文件保持
//       结构体、函数名、参数不变，将伪代码补全为可编译运行的完整 C++ 实现；
//       堆采用下标 0..size-1 存放，出队时末尾元素前移、size 减 1，空间可重复使用。
// 时间复杂度：入队 O(log n)，出队 O(log n)    空间复杂度：O(MAX_SIZE)
// ============================================================
#include <iostream>
using namespace std;

#define MAX_SIZE 100

// 教材结构体：队列中的元素
typedef struct {
    int value;                              //元素的值
    int priority;                           //元素的优先级，priority 越大，优先级越高
} PriorityQueueElement;

// 教材结构体：优先队列（顺序存储，用数组实现大根堆）
typedef struct {
    PriorityQueueElement heap[MAX_SIZE];    //用数组实现堆
    int size;                               //当前堆中元素的数量
} PriorityQueue;

// 教材代码（伪代码补全）：入队操作
void enqueue(PriorityQueue *pq, int value, int priority) {
    if (pq->size >= MAX_SIZE) {
        cout << "队列已满，无法入队" << endl;   //队列已满，无法入队
        return;
    }
    //将新元素添加到堆的末尾
    int i = pq->size;
    pq->heap[i].value = value;
    pq->heap[i].priority = priority;
    pq->size++;
    //向上调整堆（大根堆：priority 越大优先级越高）
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (pq->heap[parent].priority >= pq->heap[i].priority)
            break;                          //父结点优先级不低于新结点，调整结束
        PriorityQueueElement t = pq->heap[parent];
        pq->heap[parent] = pq->heap[i];
        pq->heap[i] = t;
        i = parent;
    }
}

// 教材代码（伪代码补全）：出队操作
PriorityQueueElement dequeue(PriorityQueue *pq) {
    if (pq->size == 0) {
        cout << "队列为空，无法出队" << endl;   //队列为空时直接退出
        PriorityQueueElement empty = {0, 0};
        return empty;
    }
    //获取堆顶元素（优先级最高的元素）
    PriorityQueueElement top = pq->heap[0];
    //将堆的最后一个元素放到堆顶
    pq->heap[0] = pq->heap[pq->size - 1];
    pq->size--;                             //元素数量减 1，末尾空出的空间可重复使用
    //向下调整堆
    int i = 0;
    while (2 * i + 1 < pq->size) {
        int c = 2 * i + 1;                  //左孩子
        if (c + 1 < pq->size &&
            pq->heap[c + 1].priority > pq->heap[c].priority)
            c++;                            //取优先级较大的孩子
        if (pq->heap[i].priority >= pq->heap[c].priority)
            break;                          //已满足大根堆性质
        PriorityQueueElement t = pq->heap[i];
        pq->heap[i] = pq->heap[c];
        pq->heap[c] = t;
        i = c;
    }
    //返回出队元素
    return top;
}

int main() {
    PriorityQueue pq;
    pq.size = 0;                            //初始时队列为空

    cout << "入队（value, priority）：(10,1) (20,5) (30,3) (40,4) (50,2)" << endl;
    enqueue(&pq, 10, 1);
    enqueue(&pq, 20, 5);
    enqueue(&pq, 30, 3);
    enqueue(&pq, 40, 4);
    enqueue(&pq, 50, 2);
    cout << "当前队列中元素个数：" << pq.size << endl;

    cout << "依次出队（应按优先级从高到低）：" << endl;
    while (pq.size > 0) {
        PriorityQueueElement e = dequeue(&pq);
        cout << "  出队：value = " << e.value << "，priority = " << e.priority << endl;
    }

    // 队列为空时出队
    PriorityQueueElement e = dequeue(&pq);
    cout << "空队出队返回：" << e.value << "（priority = " << e.priority << "）" << endl;
    return 0;
}
