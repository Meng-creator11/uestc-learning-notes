int ReadStuInfoFromStdin(student **stu)
{
    int n;

    if (scanf("%d", &n) != 1 || n <= 0)
        return 0;

    *stu = (student *)malloc(n * sizeof(student));

    if (*stu == NULL)
        return 0;

    for (int i = 0; i < n; i++)
    {
        if (scanf("%d%49s%f%f%f",
                  &(*stu)[i].id,
                  (*stu)[i].name,
                  &(*stu)[i].chinese,
                  &(*stu)[i].math,
                  &(*stu)[i].english) != 5)
        {
            free(*stu);
            *stu = NULL;
            return 0;
        }

        (*stu)[i].sum = (*stu)[i].chinese + (*stu)[i].math + (*stu)[i].english;
    }

    return n;
}

int NoPass(student stu[], int n, student **noPassStudent, int *m)
{
    if (stu == NULL || n <= 0)
        return -1;

    *m = 0;

    *noPassStudent = (student *)malloc(n * sizeof(student));

    if (*noPassStudent == NULL)
        return -1;

    for (int i = 0; i < n; i++)
    {
        if (stu[i].sum < 180)
        {
            (*noPassStudent)[*m] = stu[i];
            (*m)++;
        }
    }

    return 0;
}

int Pass(student stu[], int n, student **PassStudent, int *m)
{
    if (stu == NULL || n <= 0)
        return -1;

    *m = 0;

    student *p = (student *)malloc(n * sizeof(student));

    if (p == NULL)
        return -1;

    for (int i = 0; i < n; i++)
    {
        if (stu[i].sum >= 180)
        {
            p[*m] = stu[i];
            (*m)++;
        }
    }

    // 题目主函数重复使用了 noPassStu
    free(*PassStudent);
    *PassStudent = p;

    return 0;
}

int SortStudents(student stu[], int n)
{
    if (stu == NULL || n <= 0)
        return -1;

    student temp;

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (stu[j].sum < stu[j + 1].sum)
            {
                temp = stu[j];
                stu[j] = stu[j + 1];
                stu[j + 1] = temp;
            }
        }
    }

    return 0;
}

int SearchStudent(student stu[], int n, int id,
                  int *rank, student *rstu)
{
    if (stu == NULL || n <= 0)
        return -1;

    for (int i = 0; i < n; i++)
    {
        if (stu[i].id == id)
        {
            *rank = i + 1;
            *rstu = stu[i];

            return 0;
        }
    }

    return -1;
}