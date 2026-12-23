// ============================================================
// 文件：8.3_习题02_SqList_KthElem.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.3.3 本节试题精选
//       二、综合应用题 第 02 题；答案见 8.3.4 答案与解析（P349）
// 题目：试编写一个算法，使之能够在数组 L[1...n] 中找出第 k 小的元素
//       （从小到大排序后处于第 k 个位置的元素）。
// 算法思想：基于快速排序的划分操作。从数组 L[1...n] 中选择枢轴 pivot（随机或直接
//           取第一个）进行和快速排序一样的划分操作后，表 L[1...n] 被划分为
//           L[1...m-1] 和 L[m+1...n]，其中 L(m)=pivot。讨论 m 与 k 的大小关系：
//           1) 当 m=k 时，显然 pivot 就是所要寻找的元素，直接返回即可；
//           2) 当 m<k 时，所要寻找的元素一定落在 L[m+1...n] 中，可对 L[m+1...n]
//              递归地查找第 k 小的元素；
//           3) 当 m>k 时，所要寻找的元素一定落在 L[1...m-1] 中，可对 L[1...m-1]
//              递归地查找第 k 小的元素。
// 时间复杂度：平均 O(n)    空间复杂度：取决于划分方法（递归栈）
// 说明：教材代码中的 k 为数组下标（0 基），找第 k 小（1 基）时应传入 k-1。
// ============================================================
#include <iostream>
#include <algorithm>
using namespace std;

int kth_elem(int a[],int low,int high,int k){
    int pivot=a[low];
    int low_temp=low;       //由于下面会修改 low 与 high，在递归时又要用到它们
    int high_temp=high;
    while(low<high){
        while(low<high&&a[high]>=pivot)
            --high;
        a[low]=a[high];
        while(low<high&&a[low]<=pivot)
            ++low;
        a[high]=a[low];
    }
    a[low]=pivot;
    //上面为快速排序中的划分算法
    //以下是本算法思想中所述的内容
    if(low==k)              //由于与 k 相同，直接返回 pivot 元素
        return a[low];
    else if(low>k)          //在前一部分表中递归寻找
        return kth_elem(a,low_temp,low-1,k);
    else                    //在后一部分表中递归寻找
        return kth_elem(a,low+1,high_temp,k);
}

int main() {
    int base[] = {49, 38, 65, 97, 76, 13, 27, 49};
    int n = sizeof(base) / sizeof(base[0]);

    int sorted[8];
    for (int i = 0; i < n; i++) sorted[i] = base[i];
    sort(sorted, sorted + n);
    cout << "从小到大排序后的参照序列：[";
    for (int i = 0; i < n; i++) cout << (i ? ", " : "") << sorted[i];
    cout << "]" << endl;

    for (int k = 1; k <= n; k++) {
        int a[8];
        for (int i = 0; i < n; i++) a[i] = base[i];   // 每次用原始序列，划分会改动数组
        int val = kth_elem(a, 0, n - 1, k - 1);       // k 为下标，第 k 小对应下标 k-1
        cout << "第 " << k << " 小的元素 = " << val
             << "（参照值 " << sorted[k - 1] << "）" << endl;
    }
    return 0;
}
