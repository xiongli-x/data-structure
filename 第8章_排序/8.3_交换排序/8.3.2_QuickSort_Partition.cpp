// ============================================================
// 文件：8.3.2_QuickSort_Partition.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.3.2 快速排序（P343）
//       （考点追踪：快速排序中划分操作的应用（2016）——“典型实现如下”）
// 内容：快速排序的一趟划分 Partition
// 说明：以子表的第一个元素作为枢轴 pivot，将比枢轴小的元素逐步移至左侧，
//       比枢轴大的元素移至右侧，最终使枢轴归位。
// 时间复杂度：一趟划分 O(n)   空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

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

void Print(const ElemType A[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ", ";
        cout << A[i];
    }
    cout << "]" << endl;
}

int main() {
    // 教材 P341-P342 示例：以第一个元素 49 为枢轴，对整表做一趟划分
    ElemType A[] = {49, 38, 65, 97, 76, 13, 27, 49};
    int n = 8;

    cout << "初始序列：";
    Print(A, n);

    int k = Partition(A, 0, n - 1);

    cout << "一趟划分后：";
    Print(A, n);
    cout << "枢轴元素存放到下标 " << k << "（A[" << k << "] = " << A[k] << "）" << endl;
    cout << "其左侧元素均小于枢轴，右侧元素均大于或等于枢轴" << endl;
    return 0;
}
