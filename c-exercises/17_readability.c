#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    string text = get_string("Text:");

    int letters = 0;
    float words = 1;
    int sentences = 0;
    int i = 0;

    while (text[i] != '\0')
    {
        if (isalpha(text[i]))
        {
            letters++;
        }
        if (isspace(text[i]))
        {
            words++;
        }
        if (text[i] == '.' || text[i] == '!' || text[i] == '?')
        {
            sentences++;
        }
        i++;
    }

    float L, S;

    L = letters / words * 100;
    S = sentences / words * 100;

    int index = 0;
    float actual_index;

    actual_index = 0.0588 * L - 0.296 * S - 15.8;

    index = (int)(actual_index + 0.5);

    if (index <= 1)
    {
        printf("Before Grade 1\n");
    }
    else if (index >= 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", index);
    }
}
