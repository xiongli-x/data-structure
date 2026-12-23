// ============================================================
// 文件：8.4.2_HeapSort_BuildMaxHeap.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.4.2 堆排序（P353）
// 内容：建立大根堆 BuildMaxHeap（含其调用的向下调整 HeadAdjust）
// 说明：教材 P353 的代码框把 BuildMaxHeap 与 HeadAdjust 相邻给出；BuildMaxHeap 依赖
//       HeadAdjust，故本文件把同一代码框的 HeadAdjust 一并放入以保证独立可运行。
//       HeadAdjust 单独整理见 8.4.2_HeapSort_HeadAdjust.cpp。
// 算法思想：建堆从最后一个分支结点（i = len/2）开始，自下而上依次对每个分支结点执行
//           向下筛选：若其关键字小于左右孩子中较大者，则与之交换并继续沿该路径向下调整，
//           直至根结点，最终将无序序列构造成一个完整的大根堆。
// 时间复杂度：O(n)（建堆时间与树高成正比，关键字总比较次数不超过 4n）
// 空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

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

// 打印 A[1..len]（A[0] 为暂存单元，不打印）
void PrintHeap(ElemType A[], int len) {
    for (int i = 1; i <= len; i++) cout << A[i] << " ";
    cout << endl;
}

int main() {
    ElemType A[] = {0, 53, 17, 78, 9, 45, 65, 87, 32};  // A[1..8] 为待建堆的无序序列
    int len = 8;

    cout << "初始序列（A[1..8]）：";
    PrintHeap(A, len);

    BuildMaxHeap(A, len);

    cout << "建成的大根堆（A[1..8]）：";
    PrintHeap(A, len);
    cout << "堆顶元素（最大值）为：" << A[1] << endl;
    return 0;
}
