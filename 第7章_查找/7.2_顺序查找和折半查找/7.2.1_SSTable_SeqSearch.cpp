// ============================================================
// 文件：7.2.1_SSTable_SeqSearch.cpp
// 来源：王道《2027年数据结构考研复习指导》第7章 7.2.1 顺序查找（P265-P266）
// 内容：一般线性表的顺序查找（带哨兵 Search_Seq）
// 说明：顺序表的 0 号单元留作哨兵，从表尾（下标 TableLen）向前查找；
//       查找成功返回元素下标，查找失败返回 0。
// 时间复杂度：O(n)    空间复杂度：O(1)
// 注：教材 P265 的 for 循环内写 int i，循环变量 i 在循环外不可见，无法 return i，
//     已改为在循环前声明 int i; 再在 for 中使用（算法不变）。
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50

typedef struct{                 //查找表的数据结构（顺序表）
    ElemType *elem;             //动态数组基址
    int TableLen;               //表的长度
}SSTable;

int Search_Seq(SSTable ST,ElemType key){
    ST.elem[0]=key;                          //“哨兵”
    int i;
    for(i=ST.TableLen;ST.elem[i]!=key;--i);  //从后往前找
    return i;   //若查找成功，则返回元素下标；若查找失败，则返回 0
}

int main() {
    ElemType a[MaxSize + 1];                 //0 号单元留作哨兵
    ElemType init[] = {5, 2, 9, 1, 7, 3, 8, 4};   //无序表，数据存放于 1..8
    int n = sizeof(init) / sizeof(init[0]);
    for (int i = 0; i < n; i++)
        a[i + 1] = init[i];

    SSTable ST;
    ST.elem = a;
    ST.TableLen = n;

    cout << "查找表（下标 1.." << n << "）：";
    for (int i = 1; i <= ST.TableLen; i++) cout << ST.elem[i] << " ";
    cout << endl;

    int key = 9;
    int pos = Search_Seq(ST, key);
    cout << "查找 " << key << "：" << (pos ? "成功，下标为 " : "失败，返回 ")
         << pos << "（比较次数 " << n - pos + 1 << "）" << endl;

    key = 100;
    pos = Search_Seq(ST, key);
    cout << "查找 " << key << "：" << (pos ? "成功，下标为 " : "失败，返回 ")
         << pos << "（比较次数 " << n + 1 << "）" << endl;
    return 0;
}
