// ============================================================
// 文件：8.4.2_HeapSort.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.4.2 堆排序（P353）
// 内容：堆排序 HeapSort（含 BuildMaxHeap、HeadAdjust 与交换函数 Swap）
// 说明：HeapSort 调用了 BuildMaxHeap、HeadAdjust 以及教材中以 Swap(A[i], A[1]) 形式
//       使用的交换函数，本文件把同一代码框（及前文相邻代码框）中的函数一并放入，
//       并补充 Swap 的定义，保证独立可运行。A[1..len] 顺序存储，A[0] 为暂存单元。
// 算法思想：先将待排序序列 L[1..n] 构造成初始大根堆，此时堆顶即最大值；随后交换堆顶元素
//           与堆底元素，使最大值归位；接着将剩余 n-1 个元素重新调整为大根堆，再取出新的
//           堆顶。重复此过程，直至堆中仅剩一个元素，整个序列即有序。
// 时间复杂度：O(n log n)（建堆 O(n) + n-1 次向下调整 O(n log n)）   空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

// 教材 HeapSort 中使用的 Swap 函数（教材未给出定义，此处补充）
void Swap(ElemType &a, ElemType &b) {
    ElemType t = a;
    a = b;
    b = t;
}

void HeadAdjust(ElemType A[], int k, int len);   // 函数声明（定义见下方）

// 教材代码：将 A[1..len] 构建为大根堆
void BuildMaxHeap(ElemType A[], int len) {
    for (int i = len / 2; i > 0; i--)       //从最后一个分支结点到根结点
        HeadAdjust(A, i, len);              //反复调整子树
}

// 教材代码：对以 k 为根的子树进行调整
void HeadAdjust(ElemType A[], int k, int len) {
//对以 k 为根的子树进行调整
    A[0] = A[k];                            //A[0]暂存子树的根结点
    for (int i = 2 * k; i <= len; i *= 2) { //沿关键字较大的子结点向下筛选
        if (i < len && A[i] < A[i + 1])
            i++;                            //取关键字较大的子结点的下标
        if (A[0] >= A[i]) break;            //筛选结束
        else {
            A[k] = A[i];                    //将较大结点上移
            k = i;                          //修改 k 值，以便继续向下筛选
        }
    }
    A[k] = A[0];                            //被筛选结点的值放入最终位置
}

// 教材代码：对 A[1..len] 进行堆排序（升序）
void HeapSort(ElemType A[], int len) {
    BuildMaxHeap(A, len);                   //初始建堆
    for (int i = len; i > 1; i--) {         //执行 n-1 趟排序
        Swap(A[i], A[1]);                   //输出堆顶元素（与堆底元素交换）
        HeadAdjust(A, 1, i - 1);            //把剩余 i-1 个元素重新整理为堆
    }
}

// 打印 A[1..len]（A[0] 为暂存单元，不打印）
void PrintHeap(ElemType A[], int len) {
    for (int i = 1; i <= len; i++) cout << A[i] << " ";
    cout << endl;
}

int main() {
    ElemType A[] = {0, 53, 17, 78, 9, 45, 65, 87, 32};  // A[1..8] 为待排序序列
    int len = 8;

    cout << "初始序列（A[1..8]）：";
    PrintHeap(A, len);

    // 先单独演示初始建堆这一中间步骤
    ElemType B[] = {0, 53, 17, 78, 9, 45, 65, 87, 32};
    BuildMaxHeap(B, len);
    cout << "初始建堆后（A[1..8]）：";
    PrintHeap(B, len);

    // 完整堆排序
    HeapSort(A, len);

    cout << "堆排序后（A[1..8]，升序）：";
    PrintHeap(A, len);
    return 0;
}
