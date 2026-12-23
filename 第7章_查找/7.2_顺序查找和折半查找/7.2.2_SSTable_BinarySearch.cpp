// ============================================================
// 文件：7.2.2_SSTable_BinarySearch.cpp
// 来源：王道《2027年数据结构考研复习指导》第7章 7.2.2 折半查找（P267）
// 内容：折半查找（二分查找）Binary_Search
// 说明：仅适用于关键字有序的顺序表；low、high 指向当前查找区间的下界和上界，
//       mid 取 (low+high)/2 向下取整，查找成功返回下标，失败返回 -1。
// 时间复杂度：O(log2 n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50

typedef struct{                 //查找表的数据结构（顺序表）
    ElemType *elem;             //动态数组基址
    int TableLen;               //表的长度
}SSTable;

int Binary_Search(SSTable L,ElemType key){
    int low=0,high=L.TableLen-1,mid;
    while(low<=high){
        mid=(low+high)/2;                    //取中间位置
        if(L.elem[mid]==key)
            return mid;                      //查找成功则返回所在位置
        else if(L.elem[mid]>key)
            high=mid-1;                      //从前半部分继续查找
        else
            low=mid+1;                       //从后半部分继续查找
    }
    return -1;                               //查找失败，返回 -1
}

int main() {
    ElemType a[] = {7, 10, 13, 16, 19, 29, 32, 33, 37, 41, 43};   //升序有序表
    SSTable L;
    L.elem = a;
    L.TableLen = 11;

    cout << "有序表（下标 0.." << L.TableLen - 1 << "）：";
    for (int i = 0; i < L.TableLen; i++) cout << L.elem[i] << " ";
    cout << endl;

    int key = 32;
    int pos = Binary_Search(L, key);
    if (pos >= 0)
        cout << "查找 " << key << "：成功，下标为 " << pos << endl;
    else
        cout << "查找 " << key << "：失败" << endl;

    key = 11;
    pos = Binary_Search(L, key);
    if (pos >= 0)
        cout << "查找 " << key << "：成功，下标为 " << pos << endl;
    else
        cout << "查找 " << key << "：失败，返回 -1" << endl;

    key = 7;
    pos = Binary_Search(L, key);
    if (pos >= 0)
        cout << "查找 " << key << "：成功，下标为 " << pos << endl;
    else
        cout << "查找 " << key << "：失败" << endl;
    return 0;
}
