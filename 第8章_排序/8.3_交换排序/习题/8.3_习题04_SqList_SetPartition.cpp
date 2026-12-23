// ============================================================
// 文件：8.3_习题04_SqList_SetPartition.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.3.3 本节试题精选
//       二、综合应用题 第 04 题（2016 统考真题）；答案见 8.3.4（P350-P351）
// 题目：已知由 n（n>=2）个正整数构成的集合 A={a_k|0<=k<n}，将其划分为两个不相交
//       的子集 A1 和 A2，元素个数分别是 n1 和 n2，A1 和 A2 中的元素之和分别为 S1 和 S2。
//       设计一个尽可能高效的划分算法，满足 |n1-n2| 最小且 |S1-S2| 最大。要求：
//       1) 给出算法的基本设计思想；2) 用 C 或 C++ 描述算法，关键之处给出注释；
//       3) 说明所设计算法的平均时间复杂度和空间复杂度。
// 算法思想：由题意可知，将最小的 floor(n/2) 个元素放在 A1 中，其余的元素放在 A2 中，
//           分组结果即可满足题目要求。仿照快速排序的思想，基于枢轴将 n 个整数划分为
//           两个子集。根据划分后枢轴所处的位置 i 分别处理：
//           (1) 若 i=floor(n/2)，则分组完成，算法结束；
//           (2) 若 i<floor(n/2)，则枢轴及之前的所有元素均属于 A1，继续对 i 之后的元素
//               进行划分；
//           (3) 若 i>floor(n/2)，则枢轴及之后的所有元素均属于 A2，继续对 i 之前的元素
//               进行划分。
// 时间复杂度：平均 O(n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

int setPartition(int a[], int n){
    int pivotkey, low=0,low0=0,high=n-1,high0=n-1,flag=1,k=n/2,i;
    int s1=0,s2=0;
    while(flag){
        pivotkey=a[low];                        //选择枢轴
        while(low<high){                        //基于枢轴对数据进行划分
            while(low<high && a[high]>=pivotkey) --high;
            if(low!=high) a[low]=a[high];
            while(low<high && a[low]<=pivotkey) ++low;
            if(low!=high) a[high]=a[low];
        }                                       //end of while(low<high)
        a[low]=pivotkey;
        if(low==k-1)                            //若枢轴是第 n/2 小的元素，划分成功
            flag=0;
        else{                                   //是否继续划分
            if(low<k-1){
                low0=++low;
                high=high0;
            }
            else{
                high0=--high;
                low=low0;
            }
        }
    }
    for(i=0;i<k;i++) s1+=a[i];
    for(i=k;i<n;i++) s2+=a[i];
    return s2-s1;
}

int main() {
    int a[] = {10, 5, 8, 3, 20, 1, 2, 7};
    int n = sizeof(a) / sizeof(a[0]);

    cout << "初始集合 A：";
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << "（n = " << n << "，k = n/2 = " << n / 2 << "）" << endl;

    int diff = setPartition(a, n);

    int k = n / 2, s1 = 0, s2 = 0;
    for (int i = 0; i < k; i++) s1 += a[i];
    for (int i = k; i < n; i++) s2 += a[i];

    cout << "划分后 A1 = {";
    for (int i = 0; i < k; i++) cout << (i ? ", " : "") << a[i];
    cout << "}，n1 = " << k << "，S1 = " << s1 << endl;

    cout << "划分后 A2 = {";
    for (int i = k; i < n; i++) cout << (i > k ? ", " : "") << a[i];
    cout << "}，n2 = " << n - k << "，S2 = " << s2 << endl;

    cout << "|n1-n2| = " << (k - (n - k)) << "，|S1-S2| = " << diff
         << "（setPartition 返回 S2-S1）" << endl;
    return 0;
}
