// ============================================================
// 文件：8.6_习题03_SqList_Partition.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.6.3 本节试题精选
//      二、综合应用题 第 03 题；答案见 8.6.4 答案与解析（P380）
// 题目：设有一个数组中存放了一个无序的关键字序列 K1, K2, …, Kn。现要求将 Kn 放在
//       元素排序后的正确位置上，试编写实现该功能的算法，要求比较关键字的次数不超过 n。
// 算法思想：以 Kn 为枢轴进行一趟快速排序。将快速排序算法改为以最后一个元素为枢轴，
//           先前往后，再从后往前：比枢轴大的移到右端，比枢轴小的移到左端，
//           一趟划分结束后枢轴即位于其最终位置，且每个元素最多与枢轴比较一次。
// 时间复杂度：O(n)（一趟划分）   空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

// 教材代码：以 K[n] 为枢轴对 K[1..n] 做一趟划分，返回枢轴最终位置（排序后的正确位置）
int Partition(ElemType K[], int n) {
//交换序列K[1..n]中的记录，使枢轴到位，并返回其所在位置
    int i = 1, j = n;               //设置两个交替变量初值分别为1和n
    ElemType pivot = K[j];          //枢轴
    while (i < j) {                 //循环跳出条件
        while (i < j && K[i] <= pivot)
            i++;                    //从前往后找比枢轴大的元素
        if (i < j)
            K[j] = K[i];            //移动到右端
        while (i < j && K[j] >= pivot)
            j--;                    //从后往前找比枢轴小的元素
        if (i < j)
            K[i] = K[j];            //移动到左端
    } //while
    K[i] = pivot;                   //枢轴存放在最终位置
    return i;                       //返回存放枢轴的位置
}

// 打印 K[1..n]
void Print(ElemType K[], int n) {
    cout << "[";
    for (int i = 1; i <= n; i++) {
        if (i > 1) cout << ", ";
        cout << K[i];
    }
    cout << "]" << endl;
}

int main() {
    // K[1..8]，Kn = K[8] = 30 作为枢轴
    int n = 8;
    ElemType K[] = {0, 45, 23, 78, 12, 90, 34, 56, 30};

    cout << "初始序列 K[1..8]：";
    Print(K, n);
    ElemType pivot = K[n];
    cout << "枢轴 Kn = " << pivot << endl;

    int pos = Partition(K, n);

    cout << "一趟划分后 K[1..8]：";
    Print(K, n);
    cout << "枢轴 " << pivot << " 位于最终位置 K[" << pos << "]" << endl;
    cout << "其左侧元素均 <= 枢轴，右侧元素均 >= 枢轴，已满足排序后的正确位置" << endl;
    return 0;
}
