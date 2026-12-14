#include <stdio.h>
#include "search.h"
#include "struct.h"
#include "file.h"
#include "sort.h"

int checkByIdForDuplicate(int id)
{
    FILE *fp;
    struct crud index;
    fp = fopen("index.txt", "r");
    if (fp == NULL)
    {
        printf("File Error");
        return 1;
    }
    while (fscanf(fp, "%d:%19[^\n]\n", &index.id, index.name) == 2)
    {
        if (index.id == id)
        {
            printf("Duplicate ID exist.\n");
            fclose(fp);
            return 1;
        }
    }
    return 0;
}
int checkNumberOfRecords(FILE *fp)
{
    fseek(fp, 0, SEEK_END);
    size_t fileSize = ftell(fp);
    size_t count = fileSize / sizeof(struct crud);
    rewind(fp);
    return count;
}
void linearSearch()
{
    int s_id, found = 0;
    FILE *fp;
    struct crud items;
    fp = fopen("items.dat", "rb");
    if (fp == NULL)
    {
        printf("File Error");
        return;
    }
    printf("Enter the id of the item to search:");
    scanf("%d", &s_id);
    while ((fread(&items, sizeof(struct crud), 1, fp)) == 1)
    {
        if (items.id == s_id)
        {
            found = 1;
            printf("Item found\n");
            printf("ID:%d,Name:%s,Cattegory:%s,Price:%d,Quantity:%d\n", items.id, items.name, items.category,
                   items.price, items.quantity);
            break;
        }
    }
    if (found == 0)
        printf("Item not found\n");
    fclose(fp);
}
void binarySearch()
{
    int s_id, l, r, mid, count;
    FILE *fp;
    fp = fopen("items.dat", "rb");
    if (fp == NULL)
    {
        printf("File Error\n");
        return;
    }
    if (isEmpty(fp))
        return;
    bubble_sort();
    printf("Enter the id of item to search:");
    scanf("%d", &s_id);
    count = checkNumberOfRecords(fp);
    struct crud items[count];
    fread(items, sizeof(struct crud), count, fp);
    l = 0;
    r = count - 1;
    while (l <= r)
    {
        mid = (l + r) / 2;
        if (s_id == items[mid].id)
        {
            printf("Item found at %d index\n", mid + 1);
            printf("ID:%d,Name:%s,Cattegory:%s,Price:%d,Quantity:%d\n", items[mid].id, items[mid].name, items[mid].category,
                   items[mid].price, items[mid].quantity);
            fclose(fp);
            return;
        }
        else if (s_id < items[mid].id)
            r = mid - 1;
        else
            l = mid + 1;
    }
    printf("Element not found");
    fclose(fp);
}