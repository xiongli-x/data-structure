// ============================================================
// 文件：2.2.1_SeqList_MallocInit.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.1 顺序表的定义（P16）
// 内容：C 语言风格的初始动态分配语句
//       L.data = (ElemType *)malloc(sizeof(ElemType) * InitSize);
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

#define InitSize 10                 // 为便于演示，把初始容量设为 10

typedef struct {
    ElemType *data;
    int MaxSize, length;
} SeqList;

int main() {
    SeqList L;

    // 教材原文：C 的初始动态分配语句
    L.data = (ElemType *)malloc(sizeof(ElemType) * InitSize);
    L.MaxSize = InitSize;
    L.length = 0;

    for (int i = 0; i < InitSize; i++)          // 填满整个数组
        L.data[L.length++] = i + 1;

    cout << "malloc 分配成功，容量 = " << L.MaxSize
         << "，已存放元素个数 = " << L.length << endl;
    cout << "首元素 = " << L.data[0] << "，末元素 = " << L.data[L.length - 1] << endl;

    free(L.data);
    return 0;
}
