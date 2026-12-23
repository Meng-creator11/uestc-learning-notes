#include <stdio.h>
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

void CheckBudget(const Goods *p, int n, float budget);

int SaveToFile(const Goods *p, int n);

int LoadFromFile(Goods *p, int *n);

/*================ 主函数 ================*/

int main(void)
{
    Goods *p = NULL;

    int n = 0;          // 当前商品数量
    int choice;         // 菜单选项
    float budget = 500; // 活动预算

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
    printf("      0. 退出管理系统\n");
    printf("================================\n");
}

/*================ 添加商品 ================*/

int AddGoods(Goods *p, int *n)
{

    // 1. 判断数组是否已满
    if (*n >= 50)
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

void Statistics(const Goods *p, int n)
{
    float food = 0;
    float drink = 0;
    float other = 0;

    for (int i = 0; i < n; i++)
    {
        if (strcmp("food", (p + i)->type) == 0)
            food += (p + i)->total;
        else if (strcmp("drink", (p + i)->type) == 0)
            drink += (p + i)->total;
        else
            other += (p + i)->total;
    }
    printf("食物总价：%.2f元\n饮品总价:%.2f元\n其他总价:%.2f元", food, drink, other);
    float sum = food + drink + other;

    printf("采购总金额：%.2f元\n", sum);

    if (sum > 0)
    {
        printf("食物占比：%.2f%%\n", food / sum * 100);
        printf("饮品占比：%.2f%%\n", drink / sum * 100);
        printf("其他占比：%.2f%%\n", other / sum * 100);
    }
}

/*================ 预算检查 ================*/

void CheckBudget(const Goods *p, int n, float budget)
{
    float sum = 0;
    // 1. 累加所有商品总价
    for (int i = 0; i < n; i++)
    {
        sum += p->total;
    }
    // 2. 计算剩余预算
    float rest;
    rest = budget - sum;
    // 3. 计算预算使用率，注意除零问题
    float percentage;
    if (budget <= 0)
    {
        printf("无预算,算不了");
    }
    else
        percentage = sum / budget;
    printf("预算使用率为%.2f%%\n", percentage * 100);
    // 4. 判断是否超支，输出判断
    if (rest < 0)
    {
        printf("超预算了");
    }
    if (rest == 0)
    {
        printf("简直是规划大师");
    }
    else
        printf("预算有剩");
}

/*================ 保存文件 ================*/

int SaveToFile(const Goods *p, int n)
{
    // 1. 打开文件
    FILE *fp = fopen("goods.txt", "w");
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
    FILE *fp = fopen("goods.txt", "r");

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