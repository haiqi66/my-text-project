/*
 * 练习 06-Plus：通用查找（函数指针入门）⭐⭐⭐
 * ============================
 * 前面你写好了 find_max。这道进阶题分三步，一步步来，别跳步。
 *
 * 【第一步】写 find_min
 *   照着 find_max 写一个 find_min，签名完全一样，
 *   通过 pos 传回"最小值的下标"。
 *
 * 【第二步】发现重复
 *   写完之后你会发现 find_max 和 find_min 的代码几乎一模一样，
 *   只有 if 里的比较符号不同：
 *       find_max:  arr[i] >  arr[*pos]
 *       find_min:  arr[i] <  arr[*pos]
 *   整段循环结构完全相同。这叫"复制粘贴式编程"——软件工程里的大忌，
 *   因为你复制 10遍，改一处 bug 就得改 10 遍。
 *
 * 【第三步】合并成一个通用函数
 *   目标：写一个 find_value(arr, n, pos, cmp)，
 *   cmp 是"比较函数"，由调用者决定是找最大还是找最小。
 *
 *   这样调用：
 *       find_value(arr, n, &pos, cmp_greater);  // 找最大
 *       find_value(arr, n, &pos, cmp_less);     // 找最小
 *
 *   cmp 长什么样：
 *       函数类型是 int (*)(int, int)
 *       参数两个 int，返回 int
 *       语义：如果第一个参数"更值得留下"，返回 1；否则返回 0
 *
 *   然后写两个比较函数：
 *       int cmp_greater(int a, int b) { return a > b; }
 *       int cmp_less(int a, int b)    { return a < b; }
 *
 *   find_value 内部就把 if (arr[i] > arr[*pos]) 换成
 *       if (cmp(arr[i], arr[*pos]))
 *
 * 这道题要练的：函数指针 —— 把"函数"当成"数据"来传递。
 *   以后 qsort 排序、Python 的 key 参数、JavaScript 的回调函数，
 *   全是这个套路。你现在学的是 C 语言里最优雅的一个机制。
 *
 * 提示（三档，按需查看）：
 *   方向 →见README 里的"进阶挑战"
 *   思路 → 函数指针的声明写法：int (*cmp)(int, int)
 *          调用时不需要 * ：cmp(a, b) 就够了
 *   伪代码 → 见文件末尾
 */
#include <stdio.h>

/* ================ 第一步：find_min ================ */
/* TODO: 照着 find_max 写 find_min */

/* ================ 第二步：两个比较函数 ================ */
/* TODO: 写 cmp_greater，返回 a > b 的结果 */
int cmp_greater(int a, int b) {

}

/* TODO: 写 cmp_less，返回 a < b 的结果 */
int cmp_less(int a, int b) {

}

/* ================ 第三步：通用查找函数 ================ */
/* TODO: 参数列表写成 void find_value(int *arr, int n, int *pos,
                                   int (*cmp)(int, int))
        内部循环逻辑和 find_max 一样，
        唯一区别：比较用 cmp(arr[i], arr[*pos]) 而不是 > */

int main(void) {
    int arr[100];
    int n, pos;

    printf("请输入元素个数: ");
    scanf("%d", &n);
    printf("请输入 %d 个整数: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    /* TODO: 调用 find_value(arr, n, &pos, cmp_greater) 找最大值
       注意最后那个参数是函数名，不用加 & */

    /* TODO: 输出最大值和下标 */

    /* TODO: 再调用一次 find_value(arr, n, &pos, cmp_less) 找最小值
       注意 pos 会要被覆盖，所以每次用完再传 */

    /* TODO: 输出最小值和下标 */

    return 0;
}

/*
 * 伪代码（实在想不出来再看）：
 *
 * void find_value(int *arr, int n, int *pos, int (*cmp)(int, int)) {
 *     *pos = 0;
 *     for (int i = 1; i < n; i++) {
 *         if (cmp(arr[i], arr[*pos])) {
 *             *pos = i;
 *         }
 *     }
 * }
 *
 * main 里：
 *     int n, pos;
 *     find_value(arr, n, &pos, cmp_greater);
 *     printf("最大值：%d，下标：%d\n", arr[pos], pos);
 *     find_value(arr, n, &pos, cmp_less);
 *     printf("最小值：%d，下标：%d\n", arr[pos], pos);
 *
 * 进阶再进阶：能不能用 qsort？它的第三个参数就是函数指针：
 *     #include <stdlib.h>
 *     qsort(arr, n, sizeof(int), cmp_greater);
 * 一行代码把整个数组降序排好——这就是函数指针的威力。
 */