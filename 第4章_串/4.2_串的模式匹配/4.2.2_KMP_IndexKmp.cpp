// ============================================================
// 文件：4.2.2_KMP_IndexKmp.cpp
// 来源：王道《2027年数据结构考研复习指导》第4章 4.2.2 串的模式匹配算法——KMP算法
//       4. KMP 算法的实现（P117）
// 内容：KMP 模式匹配算法 Index_KMP
// 说明：KMP 算法的匹配过程与简单模式匹配极为相似，关键区别在于：当发生失配时，
//       主串指针 i 保持不变，仅将模式串指针 j 回退至 next[j] 所指示的位置，
//       并继续比较；特别地，当 j=0 时，将 i 和 j 同时加 1，即若模式串首字符
//       失配，则将模式串向右滑动一位，下一轮匹配从主串第 i+1 个位置开始。
// 时间复杂度：O(n+m)（求 next 为 O(m)，匹配为 O(n)）   空间复杂度：O(m)
// ============================================================
#include <iostream>
using namespace std;

#define MAXLEN 255                  // 预定义最大串长为 255
typedef struct {
    char ch[MAXLEN];                // 每个分量存储一个字符
    int length;                     // 串的实际长度
} SString;

// 求模式串 T 的 next 数组（教材 P116，供 Index_KMP 调用）
void get_next(SString T, int next[]) {
    int i = 1, j = 0;
    next[1] = 0;
    while (i < T.length) {
        if (j == 0 || T.ch[i] == T.ch[j]) {
            ++i; ++j;
            next[i] = j;            // 若 p_i=p_j，则 next[j+1]=next[j]+1
        }
        else
            j = next[j];            // 否则令 j=next[j]，循环继续
    }
}

// 教材代码（P117）：KMP 算法
int Index_KMP(SString S, SString T, int next[]) {
    int i = 1, j = 1;
    while (i <= S.length && j <= T.length) {
        if (j == 0 || S.ch[i] == T.ch[j]) {
            ++i; ++j;               // 继续比较后继字符
        }
        else
            j = next[j];            // 模式串向右滑动
    }
    if (j > T.length)
        return i - T.length;        // 匹配成功
    else
        return 0;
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
    int next[MAXLEN + 1];

    SString S, T;
    StrAssign(S, "ababcabcacbab");  // 主串
    StrAssign(T, "abcac");          // 模式串（图 4.2 示例）
    get_next(T, next);

    cout << "主串 S = ababcabcacbab（长度 " << S.length << "）" << endl;
    cout << "模式串 T = abcac，next 数组 = ";
    for (int i = 1; i <= T.length; i++) cout << (i > 1 ? " " : "") << next[i];
    cout << endl;
    int pos = Index_KMP(S, T, next);
    cout << "Index_KMP(S, T, next) = " << pos
         << "（匹配成功，子串首次出现在第 " << pos << " 个字符）" << endl;

    // 匹配失败的情况
    SString T2;
    StrAssign(T2, "abcabx");
    get_next(T2, next);
    cout << "模式串 T2 = abcabx，Index_KMP(S, T2, next) = " << Index_KMP(S, T2, next)
         << "（0 表示匹配失败）" << endl;
    return 0;
}
