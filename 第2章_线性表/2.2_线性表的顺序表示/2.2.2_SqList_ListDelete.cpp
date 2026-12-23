// ============================================================
// 文件：2.2.2_SqList_ListDelete.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.2 顺序表上基本操作的实现（P17）
// 内容：顺序表的删除操作 ListDelete
// 说明：删除顺序表 L 中第 i 个位置（1 <= i <= L.length）的元素，
//       并用引用参数 e 返回被删元素的值；若 i 非法则返回 false。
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

bool ListDelete(SqList &L, int i, ElemType &e) {
    if (i < 1 || i > L.length)              // 判断 i 的范围是否有效
        return false;
    e = L.data[i - 1];                      // 将被删除的元素赋值给 e
    for (int j = i; j < L.length; j++)      // 将第 i 个位置后的元素前移
        L.data[j - 1] = L.data[j];
    L.length--;                             // 表长减 1
    return true;
}

int main() {
    SqList L;
    L.length = 0;
    for (int i = 0; i < 5; i++)             // 初始表：10 20 30 40 50
        L.data[L.length++] = (i + 1) * 10;

    cout << "删除前：";
    for (int i = 0; i < L.length; i++) cout << L.data[i] << " ";
    cout << "（表长 " << L.length << "）" << endl;

    ElemType e;
    if (ListDelete(L, 2, e))                // 删除第 2 个元素（值为 20）
        cout << "删除第 2 个元素成功，被删元素 e = " << e << endl;
    else
        cout << "删除失败" << endl;

    cout << "删除后：";
    for (int i = 0; i < L.length; i++) cout << L.data[i] << " ";
    cout << "（表长 " << L.length << "）" << endl;

    // 删除位置非法（i = 0）
    cout << "删除第 0 个元素：" << (ListDelete(L, 0, e) ? "成功" : "失败（i 超出范围）") << endl;
    return 0;
}
