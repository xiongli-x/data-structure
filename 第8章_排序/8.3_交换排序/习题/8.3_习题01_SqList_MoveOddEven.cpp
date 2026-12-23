// ============================================================
// 文件：8.3_习题01_SqList_MoveOddEven.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.3.3 本节试题精选
//       二、综合应用题 第 01 题；答案见 8.3.4 答案与解析（P348-P349）
// 题目：已知线性表按顺序存储，且每个元素都是不相同的整数型元素，设计把所有奇数
//       移动到所有偶数前边的算法（要求时间最短，辅助空间最小）。
// 算法思想：采用基于快速排序的划分思想来设计算法，只需遍历一次即可。假设表为
//           L[1...n]，基本思想是：先从前往后找到一个偶数元素 L(i)，再从后往前
//           找到一个奇数元素 L(j)，将二者交换；重复上述过程直到 i 大于 j。
// 时间复杂度：O(n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

// 教材脚注① 给出的两两交换函数（教材习题代码中写作 Swap）
void Swap(ElemType &a, ElemType &b) {
    ElemType temp = a; a = b; b = temp;
}

void move(ElemType A[],int len){
    //对表A按奇偶进行一趟划分
    int i=0,j=len-1;    //i表示左端偶数元素的下标；j表示右端奇数元素的下标
    while(i<j){
        while(i<j&&A[i]%2!=0) i++;  //从前往后找到一个偶数元素
        while(i<j&&A[j]%2!=1) j--;  //从后往前找到一个奇数元素
        if(i<j){
            Swap(A[i],A[j]);        //交换这两个元素
            i++; j--;
        }
    }
}

void Print(const ElemType A[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ", ";
        cout << A[i];
    }
    cout << "]" << endl;
}

int main() {
    ElemType A[] = {2, 5, 8, 3, 10, 7, 4, 9};
    int n = 8;

    cout << "初始序列：";
    Print(A, n);

    move(A, n);

    cout << "移动后（奇数在前、偶数在后）：";
    Print(A, n);

    // 检验：奇数全部在偶数前边
    bool ok = true;
    for (int i = 0; i + 1 < n; i++)
        if (A[i] % 2 == 0 && A[i + 1] % 2 != 0) ok = false;
    cout << "奇偶划分检验：" << (ok ? "通过" : "失败") << endl;
    return 0;
}
