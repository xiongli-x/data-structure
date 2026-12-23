// ============================================================
// 文件：8.5.3_CountSort.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.5.3 计数排序（P366-P367）
// 内容：计数排序 CountSort
// 说明：输入数组 A[n]（元素为 0~k-1 的非负整数），输出数组 B[n]，辅助计数数组 C[k]。
//       统计每个元素出现次数 -> 累加得到小于或等于 x 的元素总数 ->
//       从后往前遍历 A，把 A[i] 放到 B[C[A[i]]-1] 并递减计数，从而保证排序稳定。
//       注：教材 P366 印刷为 `int i,C[k];`（C99 变长数组），MSVC 不支持变长数组，
//       已改为 `int i,*C; C=(int *)malloc(k*sizeof(int)); ... free(C);`，算法逻辑不变。
// 时间复杂度：O(n+k)   空间复杂度：O(n+k)（输出数组 B 长 n，计数数组 C 长 k）
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

// 教材代码：计数排序，A[0..n-1] 中元素取值 0~k-1，结果存入 B[0..n-1]
void CountSort(ElemType A[], ElemType B[], int n, int k) {
    int i, *C;      // 教材为 int C[k];
    C = (int *)malloc(k * sizeof(int));
    for (i = 0; i < k; i++)
        C[i] = 0;                       //初始化计数数组
    for (i = 0; i < n; i++)             //遍历输入数组，统计每个元素出现的次数
        C[A[i]] = C[A[i]] + 1;          //C[A[i]]保存的是等于A[i]的元素个数
    for (i = 1; i < k; i++)
        C[i] = C[i] + C[i - 1];         //C[x]保存的是小于或等于x的元素总数
    for (i = n - 1; i >= 0; i--) {      //从后往前遍历输入数组
        B[C[A[i]] - 1] = A[i];          //将元素A[i]放置到输出数组B[]的正确位置
        C[A[i]] = C[A[i]] - 1;          //更新计数数组，确保相同元素的相对顺序
    }
    free(C);
}

// 打印数组
void Print(ElemType A[], int len) {
    for (int i = 0; i < len; i++) {
        if (i) cout << ", ";
        cout << A[i];
    }
    cout << endl;
}

int main() {
    // 教材示例：A = {2, 4, 3, 0, 2, 3}，元素取值范围 0~4，故 k = 5
    ElemType A[] = {2, 4, 3, 0, 2, 3};
    int n = 6, k = 5;
    ElemType B[6];

    cout << "初始数组 A：";
    Print(A, n);

    CountSort(A, B, n, k);

    cout << "计数排序后 B：";
    Print(B, n);
    return 0;
}
