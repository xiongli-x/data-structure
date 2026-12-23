// ============================================================
// 文件：2.2_习题06_SeqList_Merge.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.3 本节试题精选
//      二、综合应用题 第 06 题；答案见 2.2.4 答案与解析（P24-P25）
// 内容：两个有序顺序表合并为新有序顺序表 Merge
// 题目：将两个有序顺序表合并为一个新的有序顺序表，并由函数返回结果顺序表。
// 算法思想：首先，按顺序不断取下两个顺序表表头较小的结点存入新的顺序表中。然后，看
//           哪个表还有剩余，将剩下的部分加到新的顺序表后面。
// 时间复杂度：O(|A|+|B|)    空间复杂度：O(1)
// 注：教材 P25 代码中 `C.maxSize` 不属于结构体成员，已修正为顺序表容量宏 `MaxSize`。
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50

// 教材函数参数用的是 SeqList，这里按教材命名该类型
typedef struct {
    ElemType data[MaxSize];
    int length;
} SeqList;

// 将有序顺序表 A 与 B 合并为一个新的有序顺序表 C
bool Merge(SeqList A, SeqList B, SeqList &C) {
    if (A.length + B.length > MaxSize)  // 大于顺序表的最大长度
        return false;
    int i = 0, j = 0, k = 0;
    while (i < A.length && j < B.length) { // 循环，两两比较，小者存入结果表
        if (A.data[i] <= B.data[j])
            C.data[k++] = A.data[i++];
        else
            C.data[k++] = B.data[j++];
    }
    while (i < A.length)                // 还剩一个没有比较完的顺序表
        C.data[k++] = A.data[i++];
    while (j < B.length)
        C.data[k++] = B.data[j++];
    C.length = k;
    return true;
}

void Print(const SeqList &L) {
    cout << "[";
    for (int i = 0; i < L.length; i++) {
        if (i) cout << ", ";
        cout << L.data[i];
    }
    cout << "]（表长 " << L.length << "）" << endl;
}

int main() {
    SeqList A, B, C;
    A.length = 0;
    B.length = 0;
    int a[] = {1, 3, 5, 7};
    int b[] = {2, 4, 6, 8, 9};
    for (int i = 0; i < 4; i++)
        A.data[A.length++] = a[i];
    for (int i = 0; i < 5; i++)
        B.data[B.length++] = b[i];

    cout << "顺序表 A：";
    Print(A);
    cout << "顺序表 B：";
    Print(B);

    if (Merge(A, B, C)) {
        cout << "合并后的顺序表 C：";
        Print(C);
    } else {
        cout << "合并失败（超出最大长度）" << endl;
    }

    // 一个表为空的情况
    SeqList E, C2;
    E.length = 0;
    if (Merge(A, E, C2)) {
        cout << "A 与空表合并后：";
        Print(C2);
    }
    return 0;
}
