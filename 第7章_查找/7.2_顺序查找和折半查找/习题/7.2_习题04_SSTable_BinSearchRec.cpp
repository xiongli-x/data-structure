// ============================================================
// 文件：7.2_习题04_SSTable_BinSearchRec.cpp
// 来源：王道《2027年数据结构考研复习指导》第7章 7.2.4 本节试题精选
//       二、综合应用题 第 04 题；答案见 7.2.5 答案与解析（P277）
// 内容：折半查找的递归算法 BinSearchRec
// 题目：写出折半查找的递归算法，初始调用时，low 为 1，high 为 ST.length。
// 算法思想：根据查找的起始位置和终止位置，将查找序列一分为二，判断所查找的
//           关键字在哪一部分，然后用新的序列的起始位置和终止位置递归求解。
// 时间复杂度：O(log2 n)    空间复杂度：O(log2 n)（递归工作栈）
// 注：教材 P277 印刷有误，mid 未声明类型、递归调用前漏写 return，
//     已修正为 int mid 与 return BinSearchRec(...)。
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50

typedef struct{             //查找表的数据结构
    ElemType    *elem;      //存储空间基址，建表时按实际长度分配，0号留空
    int         length;     //表的长度
} SSTable;

int BinSearchRec(SSTable ST,ElemType key,int low,int high){
    if(low>high)
        return 0;
    int mid=(low+high)/2;                   //取中间位置
    if(key>ST.elem[mid])                    //向后半部分查找
        return BinSearchRec(ST,key,mid+1,high);
    else if(key<ST.elem[mid])               //向前半部分查找
        return BinSearchRec(ST,key,low,mid-1);
    else
        return mid;                         //查找成功
}

int main() {
    ElemType a[MaxSize + 1];                //0 号单元留空，数据存放于 1..length
    ElemType init[] = {7, 10, 13, 16, 19, 29, 32, 33, 37, 41};
    int n = sizeof(init) / sizeof(init[0]);
    for (int i = 0; i < n; i++)
        a[i + 1] = init[i];

    SSTable ST;
    ST.elem = a;
    ST.length = n;

    cout << "有序表（下标 1.." << n << "）：";
    for (int i = 1; i <= ST.length; i++) cout << ST.elem[i] << " ";
    cout << endl;

    int key = 19;
    int pos = BinSearchRec(ST, key, 1, ST.length);
    cout << "查找 " << key << "：" << (pos ? "成功，位置为 " : "失败，返回 ") << pos << endl;

    key = 11;
    pos = BinSearchRec(ST, key, 1, ST.length);
    cout << "查找 " << key << "：" << (pos ? "成功，位置为 " : "失败，返回 ") << pos << endl;

    key = 41;
    pos = BinSearchRec(ST, key, 1, ST.length);
    cout << "查找 " << key << "：" << (pos ? "成功，位置为 " : "失败，返回 ") << pos << endl;
    return 0;
}
