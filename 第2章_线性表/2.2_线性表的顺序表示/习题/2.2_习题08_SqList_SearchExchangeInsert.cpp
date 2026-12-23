// ============================================================
// 文件：2.2_习题08_SqList_SearchExchangeInsert.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.3 本节试题精选
//      二、综合应用题 第 08 题；答案见 2.2.4 答案与解析（P25-P26）
// 内容：有序顺序表 + 折半查找，找到则与后继交换，否则插入 SearchExchangeInsert
// 题目：线性表 (a1,a2,a3,…,an) 中的元素递增有序且按顺序存储于计算机内。要求设计一个
//       算法，完成用最少时间在表中查找数值为 x 的元素，若找到，则将其与后继元素位置
//       相交换，若找不到，则将其插入表中并使表中元素仍然递增有序。
// 算法思想：顺序存储的线性表递增有序，可以顺序查找，也可以折半查找。题目要求“用最少
//           的时间在表中查找数值为 x 的元素”，这里应使用折半查找法。
// 时间复杂度：O(log2 n)（查找），插入时移动元素为 O(n)    空间复杂度：O(1)
// 注：教材 P25-P26 代码中的变量 i、t 未声明，n 未定义，已补充局部变量 i、t，
//     并用全局变量 n 表示顺序表当前长度（教材默认 n 为表长）；插入元素后补充 n++ 以维护表长。
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50

int n;                                  // 顺序表的长度（教材中 n 为表长）

void SearchExchangeInsert(ElemType A[], ElemType x) {
    int low = 0, high = n - 1, mid;     // low 和 high 指向顺序表下界和上界的下标
    int i, t;
    while (low <= high) {
        mid = (low + high) / 2;         // 找中间位置
        if (A[mid] == x) break;         // 找到 x，退出 while 循环
        else if (A[mid] < x) low = mid + 1; // 到中点 mid 的右半部去查
        else high = mid - 1;            // 到中点 mid 的左半部去查
    } // 下面两个 if 语句只会执行一个
    if (A[mid] == x && mid != n - 1) {  // 若最后一个元素与 x 相等，则不存在与其后继交换的操作
        t = A[mid]; A[mid] = A[mid + 1]; A[mid + 1] = t;
    }
    if (low > high) {                   // 查找失败，插入数据元素 x
        for (i = n - 1; i > high; i--) A[i + 1] = A[i]; // 后移元素
        A[i + 1] = x;                   // 插入 x
        n++;                            // 表长加 1
    } // 结束插入
}

void Print(ElemType A[], int len) {
    cout << "[";
    for (int i = 0; i < len; i++) {
        if (i) cout << ", ";
        cout << A[i];
    }
    cout << "]（表长 " << len << "）" << endl;
}

int main() {
    ElemType A[MaxSize];

    // 情况1：找到 x=5，且不是最后一个元素，与其后继交换
    int a1[] = {1, 3, 5, 7};
    for (int i = 0; i < 4; i++) A[i] = a1[i];
    n = 4;
    cout << "原表：";
    Print(A, n);
    SearchExchangeInsert(A, 5);
    cout << "查找 5 后：";
    Print(A, n);

    // 情况2：找到 x=7，是最后一个元素，不存在后继交换
    for (int i = 0; i < 4; i++) A[i] = a1[i];
    n = 4;
    cout << "原表：";
    Print(A, n);
    SearchExchangeInsert(A, 7);
    cout << "查找 7 后：";
    Print(A, n);

    // 情况3：找不到 x=4，插入表中保持递增
    for (int i = 0; i < 4; i++) A[i] = a1[i];
    n = 4;
    cout << "原表：";
    Print(A, n);
    SearchExchangeInsert(A, 4);
    cout << "查找 4（未找到，插入）后：";
    Print(A, n);

    // 情况4：找不到 x=0，插入表头
    for (int i = 0; i < 4; i++) A[i] = a1[i];
    n = 4;
    SearchExchangeInsert(A, 0);
    cout << "查找 0（未找到，插入）后：";
    Print(A, n);
    return 0;
}
