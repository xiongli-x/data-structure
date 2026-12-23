// ============================================================
// 文件：2.2.2_SqList_LocateElem.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.2 顺序表上基本操作的实现（P18）
// 内容：顺序表的按值查找（顺序查找）LocateElem
// 说明：在顺序表 L 中查找第一个值等于 e 的元素，返回其位序；若未找到则返回 0。
// 时间复杂度：O(n)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50

typedef struct {
    ElemType data[MaxSize];
    int length;
} SqList;

int LocateElem(SqList L, ElemType e) {
    int i;
    for (i = 0; i < L.length; i++)
        if (L.data[i] == e)                 // 下标为 i 的元素值等于 e
            return i + 1;                   // 返回其位序 i+1
    return 0;                               // 查找失败
}

int main() {
    SqList L;
    L.length = 0;
    for (int i = 0; i < 5; i++)             // 初始表：10 20 30 40 50
        L.data[L.length++] = (i + 1) * 10;

    cout << "表中元素：";
    for (int i = 0; i < L.length; i++) cout << L.data[i] << " ";
    cout << endl;

    cout << "查找 30 的位置（位序）：" << LocateElem(L, 30) << endl;
    cout << "查找 10 的位置（位序）：" << LocateElem(L, 10) << endl;
    cout << "查找 99 的位置（位序）：" << LocateElem(L, 99) << endl;
    return 0;
}
