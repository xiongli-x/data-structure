// ============================================================
// 文件：5.3_习题12_BiTree_PreToPost.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 12 题；答案见 5.3.4 答案与解析（P164）
// 题目：设有一棵满二叉树（所有结点值均不同），已知其先序序列为 pre，设计一个算法
//       求其后序序列 post。
// 算法思想：对满二叉树，任意一个结点的左右子树均含有相等的结点数，同时先序序列的
//           第一个结点作为后序序列的最后一个结点。由此将 pre[l1..h1] 转换为
//           post[l2..h2]：post[h2]=pre[l1]；取 half=(h1-l1)/2；左子树
//           pre[l1+1..l1+half] -> post[l2..l2+half-1]；右子树
//           pre[l1+half+1..h1] -> post[l2+half..h2-1]；h1<l1 时不做任何事情。
// 时间复杂度：O(n)    空间复杂度：O(log n)（满二叉树递归栈深度）
// 注：教材示例中 `ElemType *pre="ABCDEFG";` 在 C++17 中字符串字面量为 const char*，
//     不能直接赋给 char*，这里改为 `ElemType pre[]="ABCDEFG";`，结果相同。
// ============================================================
#include <cstdio>
using namespace std;

typedef char ElemType;

#define MaxSize 50

// 教材代码：将满二叉树的先序序列 pre[l1..h1] 转换为后序序列 post[l2..h2]
void PreToPost(ElemType pre[], int l1, int h1, ElemType post[], int l2, int h2) {
    int half;
    if (h1 >= l1) {
        post[h2] = pre[l1];
        half = (h1 - l1) / 2;
        PreToPost(pre, l1 + 1, l1 + half, post, l2, l2 + half - 1);   // 转换左子树
        PreToPost(pre, l1 + half + 1, h1, post, l2 + half, h2 - 1);   // 转换右子树
    }
}

// ---------- 以下为测试辅助函数（非教材内容） ----------
void Show(const char *name, ElemType a[], int n) {
    printf("%s", name);
    for (int i = 0; i < n; i++)
        printf("%c ", a[i]);
    printf("\n");
}

int main() {
    // 教材示例：满二叉树先序 ABCDEFG（7 个结点），后序应为 CDBFGEA
    ElemType pre[] = "ABCDEFG";
    ElemType post[MaxSize];
    PreToPost(pre, 0, 6, post, 0, 6);
    printf("后序序列：");
    for (int i = 0; i <= 6; i++)
        printf("%c ", post[i]);
    printf("\n（期望 C D B F G E A）\n");

    // 另一棵满二叉树：先序 ABDECFG，后序应为 DEBFGCA
    ElemType pre2[] = "ABDECFG";
    ElemType post2[MaxSize];
    PreToPost(pre2, 0, 6, post2, 0, 6);
    Show("先序 ABDECFG 的后序序列：", post2, 7);
    printf("（期望 D E B F G C A）\n");

    // 3 个结点的满二叉树：先序 ABC，后序 BCA
    ElemType pre3[] = "ABC";
    ElemType post3[MaxSize];
    PreToPost(pre3, 0, 2, post3, 0, 2);
    Show("先序 ABC 的后序序列：", post3, 3);
    printf("（期望 B C A）\n");

    // 单个结点：先序 A，后序 A
    ElemType pre4[] = "A";
    ElemType post4[MaxSize];
    PreToPost(pre4, 0, 0, post4, 0, 0);
    Show("先序 A 的后序序列：", post4, 1);
    printf("（期望 A）\n");
    return 0;
}
