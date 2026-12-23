// ============================================================
// 文件：8.4_习题06_SeqList_IsMinHeap.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.4.3 本节试题精选
//      二、综合应用题 第 06 题；答案见 8.4.4 答案与解析（P362）
// 题目：试设计一个算法，判断一个数据序列是否构成一个小根堆。
// 算法思想：将顺序表 L[1..n] 视为一棵完全二叉树，扫描所有分支结点：当 len 为偶数时，
//           有一个单分支结点 L[len/2]，先判断它与其唯一孩子 L[len]；随后对全部双分支
//           结点检查是否都不大于其两个孩子。遇到孩子结点的关键字小于根结点的关键字时
//           返回 false，扫描完后返回 true。
// 时间复杂度：O(n)    空间复杂度：O(1)
// 注：教材 P362 代码中循环变量 i 未声明，已修正为 for (int i = ...)。
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

// 教材代码：判断顺序存储的序列 A[1..len] 是否构成小根堆（下标从 1 开始）
bool IsMinHeap(ElemType A[], int len) {
    if (len % 2 == 0) {                     //len 为偶数，有一个单分支结点
        if (A[len / 2] > A[len])            //判断单分支结点
            return false;
        for (int i = len / 2 - 1; i >= 1; i--) //判断所有双分支结点
            if (A[i] > A[2 * i] || A[i] > A[2 * i + 1])
                return false;
    } else {                                //len 为奇数时，没有单分支结点
        for (int i = len / 2; i >= 1; i--)  //判断所有双分支结点
            if (A[i] > A[2 * i] || A[i] > A[2 * i + 1])
                return false;
    }
    return true;
}

void PrintSeq(ElemType A[], int len) {
    cout << "[";
    for (int i = 1; i <= len; i++) {
        if (i > 1) cout << ", ";
        cout << A[i];
    }
    cout << "]";
}

int main() {
    // A[0] 不用，有效数据为 A[1..len]
    ElemType h1[] = {0, 1, 3, 5, 7, 9, 11, 13, 15};   // 偶 len=8，小根堆
    ElemType h2[] = {0, 1, 3, 5, 7, 9, 11, 13, 2};    // 偶 len=8，A[4]=7 > A[8]=2，不是小根堆
    ElemType h3[] = {0, 1, 3, 5, 7, 9, 11, 13};       // 奇 len=7，小根堆
    ElemType h4[] = {0, 1, 4, 3, 2, 9, 11, 13, 15};   // 偶 len=8，A[2]=4 > A[4]=2，不是小根堆
    ElemType h5[] = {0, 1, 3, 5, 2, 9, 11, 13};       // 奇 len=7，A[2]=3 > A[4]=2，不是小根堆

    cout << "序列1 "; PrintSeq(h1, 8);
    cout << " len=8（偶） → " << (IsMinHeap(h1, 8) ? "构成小根堆" : "不构成小根堆") << endl;

    cout << "序列2 "; PrintSeq(h2, 8);
    cout << " len=8（偶） → " << (IsMinHeap(h2, 8) ? "构成小根堆" : "不构成小根堆") << endl;

    cout << "序列3 "; PrintSeq(h3, 7);
    cout << " len=7（奇） → " << (IsMinHeap(h3, 7) ? "构成小根堆" : "不构成小根堆") << endl;

    cout << "序列4 "; PrintSeq(h4, 8);
    cout << " len=8（偶） → " << (IsMinHeap(h4, 8) ? "构成小根堆" : "不构成小根堆") << endl;

    cout << "序列5 "; PrintSeq(h5, 7);
    cout << " len=7（奇） → " << (IsMinHeap(h5, 7) ? "构成小根堆" : "不构成小根堆") << endl;
    return 0;
}
