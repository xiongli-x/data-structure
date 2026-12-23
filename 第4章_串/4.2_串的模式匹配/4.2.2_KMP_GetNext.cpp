// ============================================================
// 文件：4.2.2_KMP_GetNext.cpp
// 来源：王道《2027年数据结构考研复习指导》第4章 4.2.2 串的模式匹配算法——KMP算法
//       4. KMP 算法的实现（P116）
// 内容：求模式串 T 的 next 数组的算法 get_next
// 说明：next[j] 的含义是：当模式串的第 j 个字符失配时，下一轮应从模式串的
//       第 next[j] 个位置继续与主串当前字符比较。设 next[j]=k，已知
//       'p1...p(k-1)' = 'p(j-k+1)...p(j-1)'，则：
//       (1) 若 p_k = p_j，则 next[j+1] = k+1；
//       (2) 若 p_k ≠ p_j，则令 k = next[k]，继续比较 p_k 与 p_j，
//           直到找到更小的 k' 或 k=0，此时 next[j+1] = k'+1。
//       next[1] = 0，next[2] = 1 为固定规则。
// 时间复杂度：O(m)（m 为模式串长）   空间复杂度：O(m)（next 数组）
// ============================================================
#include <iostream>
using namespace std;

#define MAXLEN 255                  // 预定义最大串长为 255
typedef struct {
    char ch[MAXLEN];                // 每个分量存储一个字符
    int length;                     // 串的实际长度
} SString;

// 教材代码（P116）：求模式串 T 的 next 数组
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

// 辅助函数：由字符串字面量构造 SString（字符存入 ch[1..length]，从下标 1 开始）
void StrAssign(SString &S, const char *chars) {
    int i = 0;
    while (chars[i] != '\0' && i + 1 < MAXLEN) {
        S.ch[i + 1] = chars[i];
        i++;
    }
    S.length = i;
}

// 辅助函数：按编号 1..length 输出 next 数组
void PrintNext(const SString &T, const int next[]) {
    cout << "模式串 T = ";
    for (int i = 1; i <= T.length; i++) cout << T.ch[i];
    cout << "，next[1.." << T.length << "] = ";
    for (int i = 1; i <= T.length; i++) {
        if (i > 1) cout << " ";
        cout << next[i];
    }
    cout << endl;
}

int main() {
    int next[MAXLEN + 1];

    SString T1;
    StrAssign(T1, "abcac");         // 教材 P114-P115 的示例模式串
    get_next(T1, next);
    PrintNext(T1, next);            // 期望：0 1 1 1 2

    SString T2;
    StrAssign(T2, "aaab");          // 连续重复字符的情形
    get_next(T2, next);
    PrintNext(T2, next);            // 期望：0 1 2 3

    SString T3;
    StrAssign(T3, "abaabcaba");     // 图 4.4 的模式串
    get_next(T3, next);
    PrintNext(T3, next);            // 期望：0 1 1 2 2 3 1 2 3
    return 0;
}
