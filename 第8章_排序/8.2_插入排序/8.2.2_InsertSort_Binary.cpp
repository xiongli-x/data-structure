// ============================================================
// 文件：8.2.2_InsertSort_Binary.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.2.2 折半插入排序（P334-P335）
// 内容：折半插入排序 BInsertSort（顺序表 A[1..n]，A[0] 暂存待插入元素）
// 说明：先通过折半查找确定待插入元素的位置，再统一移动元素，空出插入位置。
//       相比直接插入排序仅减少了关键字的比较次数，元素移动次数未变。
// 时间复杂度：O(n^2)（比较次数约 O(n log2 n)，移动次数仍为 O(n^2)）   空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

void BInsertSort(ElemType A[],int n){
    int i,j,low,high,mid;
    for(i=2;i<=n;i++){                  //依次将 A[2]~A[n] 插入前面的已排序序列
        A[0]=A[i];                      //将 A[i] 暂存到 A[0]
        low=1;high=i-1;                 //设置折半查找的范围
        while(low<=high){               //折半查找（默认递增有序）
            mid=(low+high)/2;           //取中间点
            if(A[mid]>A[0]) high=mid-1; //查找左半子表
            else low=mid+1;             //查找右半子表
        }
        for(j=i-1;j>=high+1;--j)
            A[j+1]=A[j];                //统一后移元素，空出插入位置
        A[high+1]=A[0];                 //插入操作
    }
}

// 打印 A[1..n]（A[0] 为暂存单元，不参与输出）
void Print(const ElemType A[], int n) {
    cout << "[";
    for (int i = 1; i <= n; i++) {
        if (i > 1) cout << ", ";
        cout << A[i];
    }
    cout << "]" << endl;
}

int main() {
    // 与 8.2.1 示例相同的初始序列：49 38 65 97 76 13 27 49
    // 下标 1..8 存放元素，下标 0 为暂存单元，初始置 0
    ElemType A[] = {0, 49, 38, 65, 97, 76, 13, 27, 49};
    int n = 8;

    cout << "初始序列：";
    Print(A, n);

    BInsertSort(A, n);

    cout << "最终结果：";
    Print(A, n);
    return 0;
}
