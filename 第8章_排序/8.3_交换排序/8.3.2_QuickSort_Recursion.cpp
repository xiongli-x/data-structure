// ============================================================
// 文件：8.3.2_QuickSort_Recursion.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.3.2 快速排序（P343）
// 内容：快速排序的递归实现 QuickSort
// 说明：教材 P343 原文：“假设划分操作已封装为函数 Partition()，其功能是对子表
//       A[low...high] 进行一趟划分，并返回枢轴元素的最终位置 k。在此基础上，
//       快速排序的递归实现如下”。为独立可编译运行，本文件在 QuickSort 之前
//       一并给出教材 P343 的 Partition 典型实现（同 8.3.2_QuickSort_Partition.cpp）。
// 时间复杂度：最好 O(nlog2n)，最坏 O(n^2)，平均 O(nlog2n)
// 空间复杂度：O(log2n)（递归工作栈）
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

// 教材 P343 划分操作的典型实现（Partition() 已封装）
int Partition(ElemType A[],int low,int high){ //一趟划分
    ElemType pivot=A[low]; //将当前表中第一个元素设为枢轴，对表进行划分
    while(low<high){       //循环跳出条件
        while(low<high&&A[high]>=pivot) --high;
        A[low]=A[high]; //将比枢轴小的元素移动到左端
        while(low<high&&A[low]<=pivot) ++low;
        A[high]=A[low]; //将比枢轴大的元素移动到右端
    }
    A[low]=pivot;           //枢轴元素存放到最终位置
    return low;             //返回存放枢轴的最终位置
}

void QuickSort(ElemType A[],int low,int high){
    if(low<high){                           //递归跳出的条件
        //Partition()就是划分操作，将表A[low...high]划分为满足上述条件的两个子表
        int pivotpos=Partition(A,low,high); //划分
        QuickSort(A,low,pivotpos-1);        //依次对两个子表进行递归排序
        QuickSort(A,pivotpos+1,high);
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
    // 教材 P341-P342 示例序列
    ElemType A[] = {49, 38, 65, 97, 76, 13, 27, 49};
    int n = 8;

    cout << "初始序列：";
    Print(A, n);

    QuickSort(A, 0, n - 1);

    cout << "最终结果：";
    Print(A, n);
    return 0;
}
