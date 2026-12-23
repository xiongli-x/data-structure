// ============================================================
// 文件：8.4.1_SelectSort_Simple.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.4.1 简单选择排序（P351）
// 内容：简单选择排序 SelectSort
// 算法思想：第 i 趟从 L[i..n] 中选出关键字最小的元素，并将其与 L[i] 交换；
//           每一趟排序均可确定一个元素的最终位置，经过 n-1 趟排序后整个表即有序。
// 时间复杂度：O(n²)（比较次数与序列初始状态无关，始终为 n(n-1)/2）
// 空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <algorithm>                        // std::swap
using namespace std;

typedef int ElemType;

// 教材代码：对 A[0..n-1] 进行简单选择排序（下标从 0 开始）
void SelectSort(ElemType A[], int n) {
    for (int i = 0; i < n - 1; i++) {       //共进行 n-1 趟
        int min = i;                        //记录最小元素位置
        for (int j = i + 1; j < n; j++)     //在 A[i...n-1]中选择最小元素
            if (A[j] < A[min]) min = j;     //更新最小元素位置
        if (min != i) swap(A[i], A[min]);   //swap()函数共移动元素 3 次
    }
}

void Print(ElemType A[], int n) {
    for (int i = 0; i < n; i++) cout << A[i] << " ";
    cout << endl;
}

int main() {
    ElemType A[] = {53, 17, 78, 9, 45, 65, 87, 32};  // 教材示例序列
    int n = sizeof(A) / sizeof(A[0]);

    cout << "初始序列：";
    Print(A, n);

    SelectSort(A, n);

    cout << "排序结果：";
    Print(A, n);
    return 0;
}
