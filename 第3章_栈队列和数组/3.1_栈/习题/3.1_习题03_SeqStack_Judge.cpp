// ============================================================
// 文件：3.1_习题03_SeqStack_Judge.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.1.4 本节试题精选
//       二、综合应用题 第 03 题；答案见 3.1.5 答案与解析（P73-P74）
// 题目：栈的初态和终态均为空，以 I 和 O 分别表示入栈和出栈，则出入栈的操作序列可表示
//       为仅由 I 和 O 组成的序列，可以操作的序列称为合法序列，否则称为非法序列。
//       1) 下面所示的序列中哪些是合法的？
//          A. IOIIOIOO    B. IOOIOIOO    C. IIIOIOIO    D. IIIOOIOO
//       2) 通过对 1) 的分析，写出一个算法，判定所给的操作序列是否合法。若合法，返回
//          true，否则返回 false（假定被判定的操作序列已存入一维数组中）。
// 算法思想：依次逐一扫描出入栈操作序列（由 I 和 O 组成的字符串），每扫描至任意一个位置
//           均需检查出栈次数（O 的个数）是否小于入栈次数（I 的个数），若大于则序列非法。
//           扫描结束后，再判断入栈和出栈次数是否相等，若不相等则为非法序列。
// 时间复杂度：O(n)    空间复杂度：O(1)
// 注：教材 P74 印刷有误，“int j=k=0;” 中 k 未声明，已修正为 “int j=0,k=0;”。
//     1) 的结论：A、D 合法，B（第 3 个操作即出栈次数大于入栈次数）和 C（入栈多于出栈，
//     终态栈非空）非法。
// ============================================================
#include <iostream>
#include <cstdio>
#include <cstdlib>
using namespace std;

// 教材代码：判定由 I、O 组成的操作序列 A 是否合法
bool Judge(char A[]) {
    int i = 0;
    int j = 0, k = 0;                       //i 为下标，j 和 k 分别为字母 I 和 O 的个数
    while (A[i] != '\0') {                  //未到字符数组尾
        switch (A[i]) {
            case 'I': j++; break;           //入栈次数增 1
            case 'O': k++;
                if (k > j) { printf("序列非法\n"); exit(0); }
        }
        i++;                                //不论 A[i] 是 I 还是 O，指针 i 均后移
    }
    if (j != k) {
        printf("序列非法\n");
        return false;
    }
    else {
        printf("序列合法\n");
        return true;
    }
}

int main() {
    // 教材 1) 中的四个序列
    char A[] = "IOIIOIOO";                  // 合法
    char B[] = "IOOIOIOO";                  // 非法：k > j 时教材代码直接 exit(0)，放最后测试
    char C[] = "IIIOIOIO";                  // 非法：入栈 5 次、出栈 3 次，终态非空
    char D[] = "IIIOOIOO";                  // 合法

    cout << "A = " << A << "，Judge 返回 " << (Judge(A) ? "true" : "false") << endl;
    cout << "D = " << D << "，Judge 返回 " << (Judge(D) ? "true" : "false") << endl;
    cout << "C = " << C << "，Judge 返回 " << (Judge(C) ? "true" : "false") << endl;
    cout << "B = " << B << " -> ";
    cout.flush();
    Judge(B);                               // 扫描到第 3 个字符即 k>j，教材代码打印后 exit(0) 退出
    return 0;
}
