// ============================================================
// 文件：2.2.2_SqList_ListInsert.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.2 顺序表上基本操作的实现（P17）
// 内容：顺序表的插入操作 ListInsert
// 说明：在顺序表 L 的第 i 个位置（1 <= i <= L.length+1）插入新元素 e，
//       若 i 超出合法范围或存储空间已满则返回 false；
//       否则将第 i 个元素及其后的所有元素依次后移一位，表长加 1。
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

bool ListInsert(SqList &L, int i, ElemType e) {
    if (i < 1 || i > L.length + 1)          // 判断 i 的范围是否有效
        return false;
    if (L.length >= MaxSize)                // 当前存储空间已满
        return false;
    for (int j = L.length; j >= i; j--)     // 将第 i 个元素及之后的元素后移
        L.data[j] = L.data[j - 1];
    L.data[i - 1] = e;                      // 在位置 i 插入 e（注意下标转换）
    L.length++;                             // 表长加 1
    return true;
}

int main() {
    SqList L;
    L.length = 0;
    for (int i = 0; i < 5; i++)             // 初始表：10 20 30 40 50
        L.data[L.length++] = (i + 1) * 10;

    cout << "插入前：";
    for (int i = 0; i < L.length; i++) cout << L.data[i] << " ";
    cout << "（表长 " << L.length << "）" << endl;

    // 在第 3 个位置插入 99，即表变为 10 20 99 30 40 50
    if (ListInsert(L, 3, 99))
        cout << "在第 3 个位置插入 99 成功" << endl;
    else
        cout << "插入失败" << endl;

    cout << "插入后：";
    for (int i = 0; i < L.length; i++) cout << L.data[i] << " ";
    cout << "（表长 " << L.length << "）" << endl;

    // 插入位置非法（i = 8）
    cout << "在第 8 个位置插入 77：" << (ListInsert(L, 8, 77) ? "成功" : "失败（i 超出范围）") << endl;
    return 0;
}
