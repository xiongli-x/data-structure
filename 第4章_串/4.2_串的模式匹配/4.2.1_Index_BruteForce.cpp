// ============================================================
// 文件：4.2.1_Index_BruteForce.cpp
// 来源：王道《2027年数据结构考研复习指导》第4章 4.2.1 简单的模式匹配算法（P111-P112）
// 内容：串的暴力匹配（简单模式匹配）算法 Index
// 说明：模式匹配是指在主串中查找与模式串 T 完全相同的子串，并返回其首次出现
//       的位置。从主串 S 的第 1 个字符开始，与模式串 T 的首字符比较：若相等，
//       则继续比较后续字符；否则，将主串的比较起点后移一位，并重新从 T 的
//       首字符开始比较；重复此过程，直至 T 中所有字符依次与主串中某段连续
//       字符完全匹配，返回该子串在主串中的起始位置；若遍历完主串仍未找到，返回 0。
// 时间复杂度：O(nm)（n 为主串长，m 为模式串长，最坏情况）   空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

#define MAXLEN 255                  // 预定义最大串长为 255
typedef struct {
    char ch[MAXLEN];                // 每个分量存储一个字符
    int length;                     // 串的实际长度
} SString;

// 教材代码（P111）：简单模式匹配算法
int Index(SString S, SString T) {
    int i = 1, j = 1;
    while (i <= S.length && j <= T.length) {
        if (S.ch[i] == T.ch[j]) {
            ++i; ++j;               // 继续比较后继字符
        }
        else {
            i = i - j + 2; j = 1;   // 指针后退重新开始匹配
        }
    }
    if (j > T.length) return i - T.length;   // 匹配成功，返回起始位置
    else return 0;                           // 匹配失败
}

// 辅助函数：由字符串字面量构造 SString（字符存入 ch[1..length]，从下标 1 开始）
void StrAssign(SString &S, const char *chars) {
    int i = 0;
    while (chars[i] != '\0' && i + 1 < MAXLEN) {
        S.ch[i + 1] = chars[i];
        i++;
    }
    S.length = i;
}

int main() {
    SString S, T;
    StrAssign(S, "ababcabcacbab");  // 图 4.2 的主串
    StrAssign(T, "abcac");          // 图 4.2 的模式串

    cout << "主串 S = ababcabcacbab（长度 " << S.length << "）" << endl;
    cout << "模式串 T = abcac（长度 " << T.length << "）" << endl;
    int pos = Index(S, T);
    cout << "Index(S, T) = " << pos << "（匹配成功，子串首次出现在第 " << pos << " 个字符）" << endl;

    // 匹配失败的情况
    SString T2;
    StrAssign(T2, "abcabx");
    cout << "模式串 T2 = abcabx，Index(S, T2) = " << Index(S, T2)
         << "（0 表示匹配失败）" << endl;

    // 模式串在主串开头出现
    SString T3;
    StrAssign(T3, "ababc");
    cout << "模式串 T3 = ababc，Index(S, T3) = " << Index(S, T3) << endl;
    return 0;
}
