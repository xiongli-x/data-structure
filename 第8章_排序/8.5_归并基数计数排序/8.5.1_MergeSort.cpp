// ============================================================
// 文件：8.5.1_MergeSort.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.5.1 归并排序（P364）
// 内容：2 路归并排序的递归实现 MergeSort（含 Merge 与辅助数组 B）
// 说明：基于分治策略：分解——将含 n 个元素的待排序表从中间分为两个子表；
//       递归求解——对两个子表分别递归地进行归并排序；合并——调用 Merge 合并两个已排序子表。
// 时间复杂度：O(n log n)   空间复杂度：O(n)（辅助数组 B）
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

int n = 7;                                                      //待排序序列长度（教材式中的 n）
ElemType *B = (ElemType *)malloc((n + 1) * sizeof(ElemType));   //辅助数组 B

// 教材代码：将 A[low..mid] 和 A[mid+1..high] 两个有序段归并成一个有序段
void Merge(ElemType A[], int low, int mid, int high) {
//表A的两段A[low..mid]和A[mid+1..high]各自有序，将它们合并成一个有序表
    int i, j, k;
    for (k = low; k <= high; k++)
        B[k] = A[k];                        //将 A 中所有元素复制到 B 中
    for (i = low, j = mid + 1, k = i; i <= mid && j <= high; k++) {
        if (B[i] <= B[j])                   //比较 B 的两个段中的元素
            A[k] = B[i++];                  //将较小值复制到 A 中
        else
            A[k] = B[j++];
    }
    while (i <= mid) A[k++] = B[i++];       //若第一个表未检测完，复制
    while (j <= high) A[k++] = B[j++];      //若第二个表未检测完，复制
}

// 教材代码：2 路归并排序的递归实现
void MergeSort(ElemType A[], int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;         //从中间划分两个子序列
        MergeSort(A, low, mid);             //对左侧子序列进行递归排序
        MergeSort(A, mid + 1, high);        //对右侧子序列进行递归排序
        Merge(A, low, mid, high);           //归并
    }
}

// 打印 A[0..len-1]
void Print(ElemType A[], int len) {
    for (int i = 0; i < len; i++) {
        if (i) cout << ", ";
        cout << A[i];
    }
    cout << endl;
}

int main() {
    // 教材图 8.9 的示例序列：{49, 38, 65, 97, 76, 13, 27}
    ElemType A[] = {49, 38, 65, 97, 76, 13, 27};

    cout << "初始序列：";
    Print(A, n);

    MergeSort(A, 0, n - 1);

    cout << "归并排序后（升序）：";
    Print(A, n);

    free(B);
    return 0;
}
