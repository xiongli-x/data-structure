// ============================================================
// 文件：8.4.2_HeapSort_HeadAdjust.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.4.2 堆排序（P353）
// 内容：大根堆的向下调整（筛选）HeadAdjust
// 说明：对以 k 为根的子树进行调整（A[1..len] 顺序存储，A[0] 为暂存单元）。
//       自根结点向下筛选：若根结点的关键字小于左右孩子中较大者，则交换，
//       交换后可能破坏下层子树的堆性质，需继续沿该路径向下调整，直至重新满足堆定义。
//       教材 P353 同一代码框中还有 BuildMaxHeap，见 8.4.2_HeapSort_BuildMaxHeap.cpp。
// 时间复杂度：O(log n)（一次调整的时间与树高成正比）   空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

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
    // 教材图 8.6(d)：根为 53，其左右子树均已是大根堆，只需对根结点 i=1 向下调整
    ElemType A[] = {0, 53, 45, 87, 32, 17, 65, 78, 9};
    int len = 8;

    cout << "调整前（A[1..8]）：";
    PrintHeap(A, len);

    HeadAdjust(A, 1, len);

    cout << "对根结点 i=1 执行 HeadAdjust 后（A[1..8]）：";
    PrintHeap(A, len);
    cout << "堆顶元素（最大值）为：" << A[1] << endl;
    return 0;
}
