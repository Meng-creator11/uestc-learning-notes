#include <stdio.h>
#include <ctype.h>

int main(void)
{
    char str[200] = {0},out[200] = {0};
    int i = 0, k = 0;
    scanf("%s", str);

    while (str[i] != '\0')
    {
        if (isalpha((unsigned char) str[i]) || isdigit((unsigned char) str[i]))
        {
            i++;
            continue;
        }

        if (k == 0 )
        {
            out[k++] = str[i];
        }
        if (str[i] != out[k - 1])
        {
            out[k++] = str[i];
        }
        i++;
    }
    out[k] = '\0';
    printf("%s\n", out);
    return 0;
}