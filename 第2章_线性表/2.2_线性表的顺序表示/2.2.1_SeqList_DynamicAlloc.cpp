// ============================================================
// 文件：2.2.1_SeqList_DynamicAlloc.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.1 顺序表的定义（P16）
// 内容：顺序表的动态分配存储结构定义
// 说明：存储数组的空间在程序执行过程中通过动态存储分配语句申请，
//       空间占满时可另开辟一块更大的空间来扩充存储空间
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

#define InitSize 100                // 表长度的初始定义

typedef struct {
    ElemType *data;                 // 指示动态分配数组的指针
    int MaxSize, length;            // 数组的最大容量和当前个数
} SeqList;                          // 动态分配数组顺序表的类型定义

int main() {
    SeqList L;                      // 声明一个动态分配的顺序表
    L.data = (ElemType *)malloc(sizeof(ElemType) * InitSize);   // 初始动态分配语句
    L.MaxSize = InitSize;
    L.length = 0;

    for (int i = 0; i < 5; i++)
        L.data[L.length++] = (i + 1) * 10;

    cout << "动态分配顺序表的初始容量 MaxSize = " << L.MaxSize << endl;
    cout << "当前表长 length = " << L.length << endl;
    cout << "表中元素：";
    for (int i = 0; i < L.length; i++)
        cout << L.data[i] << " ";
    cout << endl;

    free(L.data);                   // 释放动态申请的空间
    return 0;
}
