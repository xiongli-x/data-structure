// ============================================================
// 文件：2.2_习题07_SqList_Exchange.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.3 本节试题精选
//      二、综合应用题 第 07 题；答案见 2.2.4 答案与解析（P25）
// 内容：一维数组 + 两个顺序表的位置互换 Reverse / Exchange
// 题目：已知在一维数组 A[m+n] 中依次存放两个线性表 (a1,a2,a3,…,am) 和 (b1,b2,b3,…,bn)。
//       编写一个函数，将数组中两个顺序表的位置互换，即将 (b1,b2,b3,…,bn) 放在
//       (a1,a2,a3,…,am) 的前面。
// 算法思想：首先将数组 A[m+n] 中的全部元素 (a1,a2,a3,…,am,b1,b2,b3,…,bn) 原地逆置为
//           (bn,bn-1,bn-2,…,b1,am,am-1,am-2,…,a1)，然后对前 n 个元素和后 m 个元素
//           分别使用逆置算法，即可得到 (b1,b2,b3,…,bn,a1,a2,a3,…,am)，从而实现顺序表
//           的位置互换。
// 时间复杂度：O(m+n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int DataType;

void Reverse(DataType A[], int left, int right, int arraySize) {
    // 逆置(aleft,aleft+1,aleft+2,…,aright)为(aright,aright-1,…,aleft)
    if (left >= right || right >= arraySize)
        return;
    int mid = (left + right) / 2;
    for (int i = 0; i <= mid - left; i++) {
        DataType temp = A[left + i];
        A[left + i] = A[right - i];
        A[right - i] = temp;
    }
}

void Exchange(DataType A[], int m, int n, int arraySize) {
    /*数组 A[m+n]中，从 0 到 m-1 存放顺序表(a1,a2,a3,…,am)，从 m 到 m+n-1 存放顺序表
      (b1,b2,b3,…,bn)，算法将这两个表的位置互换*/
    Reverse(A, 0, m + n - 1, arraySize);
    Reverse(A, 0, n - 1, arraySize);
    Reverse(A, n, m + n - 1, arraySize);
}

void Print(DataType A[], int len) {
    cout << "[";
    for (int i = 0; i < len; i++) {
        if (i) cout << ", ";
        cout << A[i];
    }
    cout << "]" << endl;
}

int main() {
    // 数组 A[m+n]：前 m=3 个元素为 (a1,a2,a3)=(1,2,3)，
    // 后 n=4 个元素为 (b1,b2,b3,b4)=(4,5,6,7)
    DataType A[20] = {1, 2, 3, 4, 5, 6, 7};
    int m = 3, n = 4, arraySize = 20;

    cout << "互换前：";
    Print(A, m + n);
    Exchange(A, m, n, arraySize);
    cout << "互换后：";
    Print(A, m + n);

    // 另一组数据：m=4, n=2
    DataType B[20] = {10, 20, 30, 40, 50, 60};
    m = 4;
    n = 2;
    cout << "互换前：";
    Print(B, m + n);
    Exchange(B, m, n, arraySize);
    cout << "互换后：";
    Print(B, m + n);
    return 0;
}
