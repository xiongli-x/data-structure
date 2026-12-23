// ============================================================
// 文件：4.1.3_HString_HeapStorage.cpp
// 来源：王道《2027年数据结构考研复习指导》第4章 4.1.3 串的存储结构
//       2. 堆分配存储表示（P111）
// 内容：串的堆分配存储结构定义 HString，以及 malloc/free 动态申请与释放
// 说明：堆分配存储仍以地址连续的存储单元存放串值字符序列，但存储空间在程序
//       运行过程中动态申请获得。通过调用 malloc() 为新生成的串动态分配一块
//       大小等于串长的连续存储空间：若分配成功，返回指向该空间起始地址的指针，
//       作为串的基地址（由指针 ch 指示）；若分配失败，则返回 NULL。
//       已分配的空间可通过 free() 释放。
// 注：教材本段只给出类型定义代码框，main 为按正文 malloc()/free() 说明补充的示例。
// 时间复杂度：O(n)（复制串值）   空间复杂度：O(n)
// ============================================================
#include <iostream>
#include <cstdlib>
#include <cstring>
using namespace std;

typedef struct {
    char *ch;                       // 按串长分配存储区，ch 指向串的基地址
    int length;                     // 串的长度
} HString;

// 辅助函数：由字符串字面量构造 HString，堆区按串长动态申请空间
bool StrAssign_H(HString &S, const char *chars) {
    S.length = (int)strlen(chars);
    S.ch = (char *)malloc((S.length + 1) * sizeof(char));   // 动态分配存储区
    if (S.ch == NULL)               // 分配失败，返回 NULL
        return false;
    for (int i = 0; i < S.length; i++)
        S.ch[i] = chars[i];
    S.ch[S.length] = '\0';
    return true;
}

// 辅助函数：销毁串，释放堆区空间
void Destroy_H(HString &S) {
    if (S.ch != NULL) {
        free(S.ch);                 // 通过 free() 释放已分配的空间
        S.ch = NULL;
    }
    S.length = 0;
}

int main() {
    HString S;
    if (StrAssign_H(S, "China")) {
        cout << "串 S = \"" << S.ch << "\"，length = " << S.length << endl;
        cout << "存储空间起始地址（基地址）ch = " << (void *)S.ch << endl;
    }

    HString T;
    if (StrAssign_H(T, "DataStructure")) {
        cout << "串 T = \"" << T.ch << "\"，length = " << T.length << endl;
    }

    Destroy_H(S);
    Destroy_H(T);
    cout << "已调用 free() 释放两块动态存储区" << endl;
    return 0;
}
