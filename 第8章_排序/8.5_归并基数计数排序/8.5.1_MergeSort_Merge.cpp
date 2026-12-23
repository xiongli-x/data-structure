// ============================================================
// 文件：8.5.1_MergeSort_Merge.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.5.1 归并排序（P364）
// 内容：2 路归并操作 Merge（含辅助数组 B）
// 说明：表 A 的两段 A[low..mid] 和 A[mid+1..high] 各自有序，将它们合并成一个有序表。
//       先将两个子表的元素全部复制到辅助数组 B 中，再依次比较 B 中两段当前元素，
//       将较小者放回 A 的对应位置；一段复制完后，另一段剩余部分直接复制到 A 中。
//       教材代码框首行的 n 为序列长度，本文件取 n=10 演示一趟归并。
// 时间复杂度：O(n)（一趟归并 O(high-low+1)）   空间复杂度：O(n)（辅助数组 B）
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

int n = 10;                                                     //待排序序列长度（教材式中的 n）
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

// 打印 A[low..high]
void Print(ElemType A[], int low, int high) {
    for (int i = low; i <= high; i++) {
        if (i > low) cout << ", ";
        cout << A[i];
    }
    cout << endl;
}

int main() {
    // A[0..4] = {38, 49, 65, 97, 100}，A[5..9] = {13, 27, 76, 88, 99}，两段各自有序
    ElemType A[] = {38, 49, 65, 97, 100, 13, 27, 76, 88, 99};

    cout << "归并前 A[0..4]（有序段1）：";
    Print(A, 0, 4);
    cout << "归并前 A[5..9]（有序段2）：";
    Print(A, 5, 9);

    Merge(A, 0, 4, 9);                      // 将两段合并

    cout << "Merge 归并后 A[0..9]：";
    Print(A, 0, 9);

    free(B);
    return 0;
}
