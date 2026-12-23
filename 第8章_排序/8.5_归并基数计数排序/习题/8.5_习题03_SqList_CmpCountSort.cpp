// ============================================================
// 文件：8.5_习题03_SqList_CmpCountSort.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.5.4 本节试题精选
//      二、综合应用题 第 03 题（2021 统考真题）；答案见 8.5.5 答案与解析（P372-P373）
// 题目：已知某排序算法如下，请回答：
//       void cmpCountSort(int a[], int b[], int n) {
//           int i, j, *count;
//           count = (int *)malloc(sizeof(int) * n);
//           for (i = 0; i < n; i++) count[i] = 0;
//           for (i = 0; i < n - 1; i++)
//               for (j = i + 1; j < n; j++)
//                   if (a[i] < a[j]) count[j]++;
//                   else             count[i]++;
//           for (i = 0; i < n; i++) b[count[i]] = a[i];
//           free(count);
//       }
//       1) 若有 int a[] = {25, -10, 25, 10, 11, 19}, b[6];，则调用 cmpCountSort(a, b, 6)
//          后数组 b 中的内容是什么？
//       2) 若 a 中含有 n 个元素，则算法执行过程中，元素之间的比较次数是多少？
//       3) 该算法是稳定的吗？若是，阐述理由；否则，修改为稳定排序算法。
// 算法思想：基于计数排序的思想。count 记录比 a[i]（按待排序数组元素下标 i）小的元素个数，
//           例如 count[1]=3 表示数组 a 中有三个元素比 a[1] 小，则 a[1] 的正确位置应是 b[3]。
// 答案：1) b[6] = {-10, 10, 11, 19, 25, 25}；
//       2) 每个元素都与它后面的所有元素比较一次，总比较次数为 n(n-1)/2；
//       3) 不稳定。两元素相等时执行 else 分支使前面元素的 count 加 1，
//          导致原序列中靠前的元素排序后处于靠后的位置。
//          修改：将 if 语句改为 if (a[i] <= a[j]) count[j]++; else count[i]++;
// 时间复杂度：O(n^2)   空间复杂度：O(n)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

// 教材题目原件代码（教材 P369），该版本不稳定
void cmpCountSort(int a[], int b[], int n) {
    int i, j, *count;
    count = (int *)malloc(sizeof(int) * n);
                        //C++语言：count=new int[n];
    for (i = 0; i < n; i++)     count[i] = 0;
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (a[i] < a[j])    count[j]++;
            else                count[i]++;
    for (i = 0; i < n; i++)     b[count[i]] = a[i];
    free(count);        //C++语言：delete count;
}

// 答案 3) 修改后的稳定版本：相等时让后面的元素 count 加 1，保证相同元素相对次序不变
void cmpCountSortStable(int a[], int b[], int n) {
    int i, j, *count;
    count = (int *)malloc(sizeof(int) * n);
    for (i = 0; i < n; i++)     count[i] = 0;
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (a[i] <= a[j])   count[j]++;     // 教材答案 3) 的修改：加等号
            else                count[i]++;
    for (i = 0; i < n; i++)     b[count[i]] = a[i];
    free(count);
}

// 打印数组
void Print(const int a[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) {
        if (i) cout << ", ";
        cout << a[i];
    }
    cout << "}" << endl;
}

int main() {
    // 题目 1) 的数据
    int a[] = {25, -10, 25, 10, 11, 19};
    int b[6];
    int n = 6;

    cout << "输入 a：";
    Print(a, n);

    cmpCountSort(a, b, n);
    cout << "cmpCountSort 后 b：";
    Print(b, n);                            // 答案：{-10, 10, 11, 19, 25, 25}

    // 演示 3)：原算法不稳定——输出各元素落入 b 的下标，观察两个相等元素 25 的相对次序
    // 可见 a[0]=25 落到 b[5]，而 a[2]=25 落到 b[4]，靠前的元素排到了靠后的位置。
    {
        int count[6] = {0};
        for (int i = 0; i < n - 1; i++)
            for (int j = i + 1; j < n; j++)
                if (a[i] < a[j]) count[j]++;
                else             count[i]++;
        cout << "原算法各元素落入 b 的下标：";
        for (int i = 0; i < n; i++) {
            if (i) cout << ", ";
            cout << "a[" << i << "]=" << a[i] << "->b[" << count[i] << "]";
        }
        cout << endl;
    }

    int b2[6];
    cmpCountSortStable(a, b2, n);
    cout << "修改后（稳定版）b：";
    Print(b2, n);
    return 0;
}
