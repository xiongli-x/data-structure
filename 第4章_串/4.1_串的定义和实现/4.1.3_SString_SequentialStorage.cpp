// ============================================================
// 文件：4.1.3_SString_SequentialStorage.cpp
// 来源：王道《2027年数据结构考研复习指导》第4章 4.1.3 串的存储结构
//       1. 定长顺序存储表示（P110）
// 内容：串的定长顺序存储结构定义 SString
// 说明：用一组地址连续的存储单元存放串值的字符序列，为每个串变量预先分配
//       一个固定长度的数组。串的实际长度不得超过 MAXLEN，若超出则多余部分
//       被舍弃，称为“截断”。字符存放在 ch[1..length] 中（从下标 1 开始），
//       length 记录串的实际长度。
// 注：教材本段只给出类型定义代码框，main 为补充的测试示例。
// 时间复杂度：O(1)（存取/取长）   空间复杂度：O(MAXLEN)
// ============================================================
#include <iostream>
using namespace std;

#define MAXLEN 255                  // 预定义最大串长为 255
typedef struct {
    char ch[MAXLEN];                // 每个分量存储一个字符
    int length;                     // 串的实际长度
} SString;

// 辅助函数：由字符串字面量构造 SString（字符存入 ch[1..length]，从下标 1 开始）
void StrAssign_S(SString &S, const char *chars) {
    int i = 0;
    while (chars[i] != '\0' && i + 1 < MAXLEN) {
        S.ch[i + 1] = chars[i];
        i++;
    }
    S.length = i;                   // 串的实际长度
}

// 辅助函数：输出串值
void Print_S(const SString &S) {
    for (int i = 1; i <= S.length; i++)
        cout << S.ch[i];
}

int main() {
    SString S;
    StrAssign_S(S, "China");
    cout << "串 S = \"";
    Print_S(S);
    cout << "\"，length = " << S.length << "（字符存放在 ch[1..length]）" << endl;

    SString T;
    StrAssign_S(T, "Beijing");
    cout << "串 T = \"";
    Print_S(T);
    cout << "\"，length = " << T.length << endl;

    // 定长顺序存储：容量上限为 MAXLEN
    cout << "顺序存储容量上限 MAXLEN = " << MAXLEN
         << "，实际使用 ch[1.." << S.length << "]" << endl;
    return 0;
}
