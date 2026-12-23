/* 班级活动采购管理系统
 * 菜单 10 用整批商品和同学投票做 0-1 背包，菜单 11 按件计算能配齐多少份。
 * 两种试算分别使用菜单 12 设置的预算，均不会修改原清单。
 * 仍按原来的六列读写 goods.txt。商品单价请按元输入，最多两位小数。
 *
 * 在空清单上用菜单 1 录入三种商品。每次先输入编号，再输入其余四项。
 *     101  果汁  drink  6.00  50
 *     102  饼干  food   5.00  50
 *     103  牛奶  drink  5.00  50
 * 试验一：默认 500 元，菜单 10 依次输入 36、28、27 票。
 *         先买果汁只得 36 票，饼干和牛奶合计 55 票。多选投票允许一人投多项。
 * 试验二：菜单 12 把预算改为 368.50 元，菜单 11 输入 50 人。
 *         可配 36 份（饼干和牛奶各 36 件），若配足 50 份还差 131.50 元。
 */
#include <stdio.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define FILE_NAME "goods.txt"

/*================ 结构体定义 ================*/

typedef struct goods
{
    int id;        // 商品编号
    char name[50]; // 商品名称
    char type[30]; // 商品类别
    float price;   // 商品单价
    int quantity;  // 商品数量
    float total;   // 商品总价
} Goods;

/*================ 函数声明 ================*/

void ShowMenu(void);

int AddGoods(Goods *p, int *n);

int DeleteGoods(Goods *p, int *n);

int ModifyGoods(Goods *p, int n);

int SearchGoods(const Goods *p, int n, int id);

void PrintGoods(const Goods *p, int n);

void SortGoods(Goods *p, int n);

void Statistics(const Goods *p, int n);

void CheckBudget(const Goods *p, int n, int budget);
static void SetBudget(int *budget);
static void VotePlan(const Goods *p, int n, int budget);
static void KitPlan(const Goods *p, int n, int budget);

int SaveToFile(const Goods *p, int n);

int LoadFromFile(Goods *p, int *n);

/*================ 主函数 ================*/

int main(void)
{
    Goods *p = NULL;

    int n = 0;          // 当前商品数量
    int choice;         // 菜单选项
    int budget = 50000; // 活动预算，500 元 = 50000 分

    // 动态申请内存
    p = (Goods *)malloc(MAX_SIZE * sizeof(Goods));

    if (p == NULL)
    {
        printf("内存申请失败！\n");
        return 1;
    }

    // 读取历史数据
    LoadFromFile(p, &n);

    while (1)
    {
        ShowMenu();

        printf("请输入操作序号：");

        if (scanf("%d", &choice) != 1)
        {
            int ch;

            if (feof(stdin))
                break;

            while ((ch = getchar()) != '\n' && ch != EOF)
                ;

            printf("输入错误，请重新输入！\n");
            continue;
        }

        switch (choice)
        {
        case 1:
            AddGoods(p, &n);
            break;

        case 2:
            DeleteGoods(p, &n);
            break;

        case 3:
            ModifyGoods(p, n);
            break;

        case 4:
        {
            int id;

            printf("请输入需要查询的商品编号：");

            if (scanf("%d", &id) != 1)
            {
                printf("编号输入错误！\n");
                break;
            }

            int index = SearchGoods(p, n, id);

            if (index == -1)
                printf("未找到该商品！\n");
            else
                PrintGoods(p + index, 1);

            break;
        }

        case 5:
            PrintGoods(p, n);
            break;

        case 6:
            SortGoods(p, n);
            break;

        case 7:
            Statistics(p, n);
            break;

        case 8:
            CheckBudget(p, n, budget);
            break;

        case 9:
            SaveToFile(p, n);
            break;

        case 10:
            VotePlan(p, n, budget);
            break;

        case 11:
            KitPlan(p, n, budget);
            break;

        case 12:
            SetBudget(&budget);
            break;

        case 0:
            printf("正在退出系统……\n");
            free(p);
            return 0;

        default:
            printf("无效选项，请重新输入！\n");
        }
    }

    free(p);

    return 0;
}

/*================ 菜单函数 ================*/

void ShowMenu(void)
{
    printf("\n");
    printf("================================\n");
    printf("     班级活动采购管理系统\n");
    printf("================================\n");
    printf("      1. 添加商品信息\n");
    printf("      2. 删除商品信息\n");
    printf("      3. 修改商品信息\n");
    printf("      4. 查询商品信息\n");
    printf("      5. 显示全部商品\n");
    printf("      6. 商品总价排序\n");
    printf("      7. 分类统计支出\n");
    printf("      8. 活动预算检查\n");
    printf("      9. 保存商品信息\n");
    printf("  ---------- 采购试算 ----------\n");
    printf("     10. 按投票选购整批商品\n");
    printf("     11. 每人一份套餐测算\n");
    printf("     12. 设置本次活动预算\n");
    printf("      0. 退出管理系统\n");
    printf("================================\n");
}

/*================ 添加商品 ================*/

int AddGoods(Goods *p, int *n)
{

    // 1. 判断数组是否已满
    if (*n >= MAX_SIZE)
    {
        printf("商品数量已达到上限，请勿继续添加！\n");
        return -1;
    }

    // 指向待添加商品的位置
    Goods *temp = p + *n;
    int ch;

    // 2. 输入商品编号
    printf("请输入商品编号：");

    if (scanf("%d", &temp->id) != 1)
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;

        printf("编号输入错误！\n");
        return -1;
    }

    // 3. 判断商品编号是否重复
    if (SearchGoods(p, *n, temp->id) != -1)
    {
        printf("商品编号重复！\n");
        return -1;
    }

    // 4. 输入其余商品信息并检查合法性
    printf("请输入商品名称、类别、单价、数量：\n");

    if (scanf("%49s %19s %f %d",
              temp->name,
              temp->type,
              &temp->price,
              &temp->quantity) != 4)
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;

        printf("请按规范输入！\n");
        return -1;
    }

    if (temp->price < 0 || temp->quantity <= 0)
    {
        printf("商品价格或数量不合法！\n");
        return -1;
    }

    // 5. 计算商品总价
    temp->total = temp->price * temp->quantity;

    // 6. 商品数量加一
    (*n)++;

    printf("商品添加成功！\n");

    return 1;
}

/*================ 删除商品 ================*/

int DeleteGoods(Goods *p, int *n)
{
    // 1. 判断是否为空
    if (*n == 0)
    {
        printf("还未添加商品！\n");
        return -1;
    }

    // 2. 输入需要删除的商品编号
    int id;
    printf("请输入需要删除的商品编号：");

    if (scanf("%d", &id) != 1)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;

        printf("输入错误！\n");
        return -1;
    }

    // 3. 调用 SearchGoods 获得数组下标
    int index = SearchGoods(p, *n, id);

    if (index == -1)
    {
        printf("未找到该商品！\n");
        return -1;
    }

    // 4. 将后面的元素依次向前移动
    for (int i = 0; i < *n - index - 1; i++)
    {
        *(p + index + i) = *(p + index + i + 1);
    }

    // 5. 商品数量减一
    (*n)--;

    printf("商品删除成功！\n");
    return 1;
}

/*================ 修改商品 ================*/

int ModifyGoods(Goods *p, int n)
{
    // 1. 判断商品是否为空
    if (n == 0)
    {
        printf("还未添加商品！\n");
        return -1;
    }

    // 2. 输入需要修改的商品编号
    int id;
    int ch;

    printf("请输入需要修改的商品编号：");

    if (scanf("%d", &id) != 1)
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;

        printf("输入错误！\n");
        return -1;
    }

    // 3. 查找商品
    int index = SearchGoods(p, n, id);

    if (index == -1)
    {
        printf("未找到该商品！\n");
        return -1;
    }

    // 4. 创建商品副本
    Goods temp = *(p + index);

    // 5. 输入新的商品信息
    printf("请输入商品名称、类别、单价、数量：\n");

    if (scanf("%49s %19s %f %d",
              temp.name,
              temp.type,
              &temp.price,
              &temp.quantity) != 4)
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;

        printf("请按规范输入！\n");
        return -1;
    }

    // 6. 检查数据合法性
    if (temp.price < 0 || temp.quantity <= 0)
    {
        printf("商品价格或数量不合法！\n");
        return -1;
    }

    // 7. 重新计算总价
    temp.total = temp.price * temp.quantity;

    // 8. 将修改后的商品写回原数组
    *(p + index) = temp;

    printf("商品修改成功！\n");

    return 1;
}

/*================ 查找商品 ================*/

int SearchGoods(const Goods *p, int n, int id)
{
    /*
     * 使用顺序查找
     * 查找成功返回数组下标
     * 查找失败返回 -1
     */
    for (int i = 0; i < n; i++)
    {
        if ((p + i)->id == id)
            return i;
    }

    return -1;
}

/*================ 显示商品 ================*/

void PrintGoods(const Goods *p, int n)
{
    if (n == 0)
    {
        printf("暂无商品信息！\n");
        return;
    }

    printf("编号\t名称\t类别\t单价\t数量\t总价\n");

    for (int i = 0; i < n; i++)
    {
        printf("%d\t%s\t%s\t%.2f\t%d\t%.2f\n",
               p[i].id,
               p[i].name,
               p[i].type,
               p[i].price,
               p[i].quantity,
               p[i].total);
    }
}

/*================ 商品排序 ================*/

void SortGoods(Goods *p, int n)
{
    /*
     * 使用冒泡排序
     * 第一关键字：商品总价降序
     * 第二关键字：商品名称升序
     */

    Goods temp;

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if ((p + j)->total < (p + j + 1)->total || (((p + j)->total == (p + j + 1)->total) && (strcmp((p + j)->name, (p + j + 1)->name) > 0)))
            {
                temp = *(p + j);
                *(p + j) = *(p + j + 1);
                *(p + j + 1) = temp;
            }
        }
    }
}
/*================ 分类统计 ================*/

// 分类统计和套餐试算使用同一套规则。
static int GoodsKind(const char *type)
{
    if (strcmp(type, "food") == 0 || strcmp(type, "食物") == 0 ||
        strcmp(type, "食品") == 0 || strcmp(type, "零食") == 0)
        return 0;
    if (strcmp(type, "drink") == 0 || strcmp(type, "饮品") == 0 ||
        strcmp(type, "饮料") == 0)
        return 1;
    return 2;
}

void Statistics(const Goods *p, int n)
{
    float food = 0;
    float drink = 0;
    float other = 0;

    for (int i = 0; i < n; i++)
    {
        int kind = GoodsKind(p[i].type);
        if (kind == 0)
            food += (p + i)->total;
        else if (kind == 1)
            drink += (p + i)->total;
        else
            other += (p + i)->total;
    }
    printf("食物总价：%.2f元\n饮品总价：%.2f元\n其他总价：%.2f元\n", food, drink, other);
    float sum = food + drink + other;

    printf("采购总金额：%.2f元\n", sum);

    if (sum > 0)
    {
        printf("食物占比：%.2f%%\n", food / sum * 100);
        printf("饮品占比：%.2f%%\n", drink / sum * 100);
        printf("其他占比：%.2f%%\n", other / sum * 100);
    }
}

/*================ 预算与采购方案 ================*/

/* 和原程序共用 Goods、goods.txt。试算结果只打印，不改商品或文件。
 * 商品按原文件的两位小数计价。比较预算和做背包时用整数“分”。
 */
static int Cents(double yuan)
{
    if (!(yuan >= 0 && yuan * 100.0 <= INT_MAX - 0.5))
        return -1;
    return (int)(yuan * 100.0 + 0.5);
}

static void SetBudget(int *budget)
{
    char text[64], *end;
    printf("输入本次活动预算（元，退出后恢复默认值）：");
    if (scanf("%63s", text) != 1)
        return;
    double value = strtod(text, &end);
    int amount = Cents(value);
    if (*end != '\0' || amount < 0)
    {
        printf("预算无效，保留原值。\n");
        return;
    }
    *budget = amount;
    printf("本次预算已设为 %.2f 元。\n", *budget / 100.0);
}

void CheckBudget(const Goods *p, int n, int budget)
{
    long long sum = 0;
    for (int i = 0; i < n; i++)
    {
        int amount = Cents(p[i].total);
        if (amount < 0)
        {
            printf("请检查编号 %d 的商品总价。\n", p[i].id);
            return;
        }
        sum += amount;
    }

    printf("采购总额 %.2f 元，预算 %.2f 元。\n", sum / 100.0, budget / 100.0);
    if (budget > 0)
        printf("预算使用率 %.2f%%\n", sum * 100.0 / budget);
    if (sum > budget)
        printf("超支 %.2f 元，可用菜单 10 或 11 试算。\n", (sum - budget) / 100.0);
    else if (sum == budget)
        printf("刚好用完预算。\n");
    else
        printf("剩余 %.2f 元。\n", (budget - sum) / 100.0);
}

/* 先读字符串再转整数，避免把 3.5 误当作 3 票。 */
static int ReadInt(int low, int high, int *out)
{
    char text[64], *end;
    if (scanf("%63s", text) != 1)
        return 0;
    errno = 0;
    long value = strtol(text, &end, 10);
    if (errno == ERANGE || *end != '\0' || value < low || value > high)
        return 0;
    *out = (int)value;
    return 1;
}

/*================ 10. 按投票选购整批商品 ================*/

/* 欧几里得算法。若商品分别是 300 元和 250 元，背包可用 50 元作一格。 */
static int Gcd(int a, int b)
{
    while (b != 0)
    {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

/* 用一种直观的买法作对照。每轮都选买得起且票数最多的商品，
 * 同票优先便宜的。必买项的费用已经从两种算法的预算中扣除。
 */
static int GreedyVotes(const int cost[], const int votes[], int n, int budget)
{
    int used[MAX_SIZE] = {0};
    int score = 0;
    for (int round = 0; round < n; round++)
    {
        int best = -1;
        for (int i = 0; i < n; i++)
        {
            if (used[i] || votes[i] <= 0 || cost[i] > budget)
                continue;
            if (best == -1 || votes[i] > votes[best] ||
                (votes[i] == votes[best] && cost[i] < cost[best]))
                best = i;
        }
        if (best == -1)
            break;
        used[best] = 1;
        budget -= cost[best];
        score += votes[best];
    }
    return score;
}

/* 0-1 背包。每种商品只能整批选一次，已预留的必买项不再参与竞争。
 * dp[i][j] 表示只考虑前 i 种商品、预算最多 j 格时能获得的最高票数。
 * 返回最高票数，chosen 记录选中了哪些商品。失败返回 -1。
 */
static int VoteKnapsack(const int cost[], const int votes[], int n,
                        int budget, int chosen[])
{
    int unit = 0;
    long long sum = 0;
    for (int i = 0; i < n; i++)
    {
        if (votes[i] > 0 && cost[i] <= budget)
        {
            unit = Gcd(unit, cost[i]);
            sum += cost[i];
        }
    }
    // 如果所有单独买得起的候选项加起来也没超支，直接全选。
    if (sum <= budget)
    {
        int score = 0;
        for (int i = 0; i < n; i++)
        {
            if (votes[i] > 0 && cost[i] <= budget)
            {
                chosen[i] = 1;
                score += votes[i];
            }
        }
        return score;
    }
    // 此时 sum > budget，至少有一个正价格，因此 unit 一定大于 0。
    int capacity = budget / unit;
    size_t cols = (size_t)capacity + 1;

    // 整张表连续存放，dp[i] 指向第 i 行。第 0 行初值全为 0。
    int *dp[MAX_SIZE + 1];
    if (cols > (64u * 1024 * 1024 / sizeof(int)) / (size_t)(n + 1))
        return -1;                       // 防止异常大预算耗尽内存
    dp[0] = calloc((size_t)(n + 1) * cols, sizeof(int));
    if (dp[0] == NULL)
        return -1;

    for (int i = 0; i < n; i++)
    {
        dp[i + 1] = dp[i] + cols;
        int weight = cost[i] / unit;
        for (int j = 0; j <= capacity; j++)
        {
            dp[i + 1][j] = dp[i][j];     // 方案一：不选当前商品
            if (votes[i] <= 0 || cost[i] > budget || j < weight)
                continue;

            // 方案二：选当前商品。剩余预算只能用于前 i 种商品。
            int score = dp[i][j - weight] + votes[i];
            if (score > dp[i + 1][j])
                dp[i + 1][j] = score;
        }
    }

    // 同票时选花费最低的方案，再从最后一行倒推商品编号。
    int best = dp[n][capacity];
    int j = capacity;
    while (j > 0 && dp[n][j - 1] == best)
        j--;
    for (int i = n - 1; i >= 0; i--)
    {
        if (dp[i + 1][j] > dp[i][j])
        {
            chosen[i] = 1;
            j -= cost[i] / unit;
        }
    }
    free(dp[0]);
    return best;
}

static void VotePlan(const Goods *p, int n, int budget)
{
    int cost[MAX_SIZE], votes[MAX_SIZE], chosen[MAX_SIZE] = {0};
    long long reserved = 0;
    if (n == 0)
    {
        printf("请先添加商品。\n");
        return;
    }

    printf("\n投票选购 | 预算 %.2f 元 | 每种商品按整批购买\n", budget / 100.0);
    printf("逐项输入票数，-1 表示必买，0 表示跳过。票数只用于本次试算。\n");
    for (int i = 0; i < n; i++)
    {
        cost[i] = Cents(p[i].total);
        if (cost[i] < 0)
        {
            printf("请检查编号 %d 的商品总价。\n", p[i].id);
            return;
        }
        printf("[%d] %s × %d（%.2f 元）票数：",
               p[i].id, p[i].name, p[i].quantity, cost[i] / 100.0);
        if (!ReadInt(-1, INT_MAX / MAX_SIZE, &votes[i]))
        {
            printf("票数无效，已取消本次试算。\n");
            return;
        }
        if (votes[i] == -1)
        {
            reserved += cost[i];
            chosen[i] = 1;
        }
    }
    if (reserved > budget)
    {
        printf("必买项共 %.2f 元，还差 %.2f 元。\n",
               reserved / 100.0, (reserved - budget) / 100.0);
        return;
    }

    int available = budget - (int)reserved;
    int best = VoteKnapsack(cost, votes, n, available, chosen);
    if (best < 0)
    {
        printf("背包表过大或内存不足，请缩小预算后重试。\n");
        return;
    }
    int greedy = GreedyVotes(cost, votes, n, available);
    printf("\n同一预算下，优先买高票商品得 %d 票，背包方案得 %d 票。\n", greedy, best);
    if (best > greedy)
        printf("换个组合可多得 %d 票。\n", best - greedy);

    int spent = 0, count = 0;
    printf("\n推荐清单（按整批购买，同票优先省钱）\n");
    for (int i = 0; i < n; i++)
    {
        if (chosen[i])
        {
            printf("  [%d] %s × %d  %.2f 元  ", p[i].id, p[i].name,
                   p[i].quantity, cost[i] / 100.0);
            if (votes[i] == -1)
                printf("必买\n");
            else
                printf("%d 票\n", votes[i]);
            spent += cost[i];
            count++;
        }
    }
    if (count == 0)
        printf("  没有符合条件的商品。\n");
    printf("选中 %d 种，可选商品合计 %d 票。\n", count, best);
    printf("共 %.2f 元，剩余 %.2f 元。原清单未更改。\n",
           spent / 100.0, (budget - spent) / 100.0);
}

/*================ 11. 计算能配齐多少份套餐 ================*/

/* 按单价从低到高拿够 k 件食物和 k 件饮品。每种最多拿原清单数量。
 * 同类商品可以互相替换，所以优先取便宜的就能得到最低费用。
 * 返回费用（分），库存不足返回 -1。buy 记录每种商品应拿几件。
 */
static long long KitCost(const Goods *p, int n, const int order[],
                         int k, int buy[])
{
    int need[2] = {k, k};
    long long total = 0;
    for (int i = 0; i < n; i++)
    {
        int j = order[i];
        int kind = GoodsKind(p[j].type);
        buy[j] = 0;
        if (kind == 2 || need[kind] == 0)
            continue;
        int take = p[j].quantity < need[kind] ? p[j].quantity : need[kind];
        buy[j] = take;
        need[kind] -= take;
        total += (long long)take * Cents(p[j].price);
    }
    if (need[0] || need[1])
        return -1;
    return total;
}

static void KitPlan(const Goods *p, int n, int budget)
{
    int order[MAX_SIZE] = {0}, buy[MAX_SIZE], people;
    long long stock[2] = {0, 0};
    if (n == 0)
    {
        printf("请先添加商品。\n");
        return;
    }

    printf("\n每人一份 | 预算 %.2f 元 | 食物 1 件 + 饮品 1 件\n", budget / 100.0);
    printf("食物填 food，饮品填 drink。可拆分数量，其他用品不计入套餐。\n");
    printf("请输入参加人数：");
    if (!ReadInt(1, INT_MAX, &people))
    {
        printf("人数必须是正整数。\n");
        return;
    }

    // 插入排序只移动下标，原清单的顺序和数量都保持不变。
    for (int i = 0; i < n; i++)
    {
        int kind = GoodsKind(p[i].type);
        if (kind != 2)
        {
            if (Cents(p[i].price) < 0)
            {
                printf("请检查编号 %d 的单价。\n", p[i].id);
                return;
            }
            stock[kind] += p[i].quantity;
        }
        int j = i;
        while (j > 0 && p[order[j - 1]].price > p[i].price)
        {
            order[j] = order[j - 1];
            j--;
        }
        order[j] = i;
    }

    // 若 k 份买得起，更少的份数也一定买得起。二分查找最大的可行值。
    int low = 0, high = people;
    while (low < high)
    {
        int mid = high - (high - low) / 2;  // 取靠右的中点，避免卡在相邻两个数上
        long long cost = KitCost(p, n, order, mid, buy);
        if (cost >= 0 && cost <= budget)
            low = mid;
        else
            high = mid - 1;
    }

    // 最后一次试算可能失败，所以按最终人数重新生成清单。
    long long spent = KitCost(p, n, order, low, buy);
    printf("\n可配齐 %d / %d 份，还缺 %d 份。\n", low, people, people - low);
    for (int i = 0; i < n; i++)
    {
        int j = order[i];
        if (buy[j] > 0)
            printf("  [%d] %s × %d  %.2f 元\n", p[j].id, p[j].name,
                   buy[j], buy[j] * (Cents(p[j].price) / 100.0));
    }
    printf("最低费用 %.2f 元，剩余 %.2f 元。原清单未更改。\n",
           spent / 100.0, (budget - spent) / 100.0);
    if (stock[0] < people || stock[1] < people)
    {
        if (stock[0] < people)
            printf("全员配齐还缺 %lld 件食物。\n", people - stock[0]);
        if (stock[1] < people)
            printf("全员配齐还缺 %lld 件饮品。\n", people - stock[1]);
    }
    else if (low < people)
    {
        long long full = KitCost(p, n, order, people, buy);
        printf("配齐全班最低需 %.2f 元，还差 %.2f 元。\n",
               full / 100.0, (full - budget) / 100.0);
    }
}

/*================ 保存文件 ================*/

int SaveToFile(const Goods *p, int n)
{
    // 1. 打开文件
    FILE *fp = fopen(FILE_NAME, "w");
    // 2. 判断文件是否打开成功
    if (fp == NULL)
    {
        printf("文件打开失败!\n");
        return -1;
    }
    // 3. 写入商品信息
    int f;
    for (int i = 0; i < n; i++)
    {
        f = fprintf(fp, "%d %s %s %.2f %d %.2f\n",
                    (p + i)->id,
                    (p + i)->name,
                    (p + i)->type,
                    (p + i)->price,
                    (p + i)->quantity,
                    (p + i)->total);

        // 4. 检查每一次写入结果
        if (f < 0)
        {
            printf("第%d件商品写入失败!\n", i + 1);
            fclose(fp);
            return -1;
        }
    }
    // 5. 关闭文件
    if (fclose(fp) != 0)
    {
        printf("文件关闭失败！\n");
        return -1;
    }
    printf("成功保存%d件商品!\n", n);
    return 1;
}

/*================ 读取文件 ================*/

int LoadFromFile(Goods *p, int *n)
{ // 1. 使用 fopen 打开文件，采用 r 模式
    FILE *fp = fopen(FILE_NAME, "r");

    // 2. 判断文件是否打开成功
    if (fp == NULL)
    {
        printf("文件打开失败或文件不存在！\n");
        return -1;
    }

    // 3. 使用 fscanf 读取商品信息
    Goods temp;
    Goods buffer[MAX_SIZE];
    int count = 0;
    int f;

    while (1)
    {
        f = fscanf(fp, "%d %49s %19s %f %d %f",
                   &temp.id,
                   temp.name,
                   temp.type,
                   &temp.price,
                   &temp.quantity,
                   &temp.total);

        // 4. 检查读取结果及数组容量

        // 正常到达文件末尾
        if (f == EOF && !ferror(fp))
        {
            break;
        }

        // 判断商品信息是否读取完整
        if (f != 6)
        {
            printf("第%d件商品读取失败!\n", count + 1);
            fclose(fp);
            return -1;
        }

        // 判断数组是否已满
        if (count >= MAX_SIZE)
        {
            printf("商品数量超过数组容量！\n");
            fclose(fp);
            return -1;
        }

        // 检查商品数据是否合法
        if (temp.price < 0 || temp.quantity <= 0)
        {
            printf("第%d件商品数据不合法!\n", count + 1);
            fclose(fp);
            return -1;
        }

        // 将商品存入临时数组
        buffer[count] = temp;
        count++;
    }

    // 5. 关闭文件
    if (fclose(fp) != 0)
    {
        printf("文件关闭失败！\n");
        return -1;
    }

    // 6. 更新商品数组及商品数量
    for (int i = 0; i < count; i++)
    {
        *(p + i) = buffer[i];
    }
    *n = count;

    printf("成功读取%d件商品!\n", count);
    return 1;
}
