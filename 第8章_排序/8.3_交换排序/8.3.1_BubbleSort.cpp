// ============================================================
// 文件：8.3.1_BubbleSort.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.3.1 冒泡排序（P340-P341）
// 内容：冒泡排序 BubbleSort
// 说明：从后往前依次比较相邻元素的关键字，若为逆序（A[j-1]>A[j]）则交换；
//       每一趟都会将当前未排序部分中的最小元素放到其最终位置（如气泡上浮）。
//       设置 flag 标志本趟是否发生交换，若未发生交换说明表已有序，算法提前结束。
// 注：教材 P340 脚注① 说明：本章多处要两两交换元素，为使代码更简洁，使用函数
//     swap(int &a, int &b)，其定义如下：int temp=a; a=b; b=temp;
//     此处直接使用标准库的 swap（功能相同）。
// 时间复杂度：最好 O(n)，最坏 O(n^2)，平均 O(n^2)   空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

void BubbleSort(ElemType A[],int n){
    for(int i=0;i<n-1;i++){
        bool flag=false;                //表示本趟冒泡是否发生交换的标志
        for(int j=n-1;j>i;j--)          //一趟冒泡过程
            if(A[j-1]>A[j]){            //若为逆序
                swap(A[j-1],A[j]);      //使用封装的 swap 函数①交换
                flag=true;
            }
        if(flag==false)
            return;                     //本趟遍历后没有发生交换，说明表已经有序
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
    // 教材图 8.3 冒泡排序示例（从后往前冒泡，每趟把最小元素上浮到前面）
    ElemType A[] = {49, 38, 65, 97, 76, 13, 27, 49};
    int n = 8;

    cout << "初始序列：";
    Print(A, n);

    BubbleSort(A, n);

    cout << "最终结果：";
    Print(A, n);

    // 初始序列已有序的情况：只需一趟冒泡（n-1 次比较、0 次交换），flag 保持 false 提前返回
    ElemType B[] = {13, 27, 38, 49, 49, 65, 76, 97};
    cout << "已有序序列：";
    Print(B, n);
    BubbleSort(B, n);
    cout << "排序后：";
    Print(B, n);
    return 0;
}
