#include <stdio.h>
#include "struct.h"
#include "sort.h"
#include "search.h"
#include "file.h"

void bubble_sort()
{
    FILE *fp;
    int count, i, j, flag = 0;
    struct crud temp[1];
    fp = fopen("items.dat", "rb+");
    if (fp == NULL)
    {
        printf("File Error");
        return;
    }
    if (isEmpty(fp))
        return;
    count = checkNumberOfRecords(fp);
    struct crud items[count];
    fread(items, sizeof(struct crud), count, fp);
    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - 1 - i; j++)
        {
            flag = 0;
            if (items[j].id > items[j + 1].id)
            {
                temp[0] = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp[0];
                flag = 1;
            }
        }
        if (flag == 0)
        {
            printf("Sorted\n");
            break;
        }
    }

    rewind(fp);
    fwrite(items, sizeof(struct crud), count, fp);
    fclose(fp);
}