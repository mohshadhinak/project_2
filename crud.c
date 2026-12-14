#include <stdio.h>
#include <string.h>
#include "struct.h"
#include "crud.h"
#include "file.h"
#include "search.h"

void add(void)
{
    FILE *fp, *fp_n;
    struct crud items[1];
    fp = fopen("items.dat", "ab");
    fp_n = fopen("index.txt", "a");
    if (fileOpenError(fp, fp_n))
        return;
    printf("Enter the id:");
    scanf(" %d", &items[0].id);
    getchar();
    if (checkByIdForDuplicate(items[0].id))
        return;
    printf("Enter the name of item:");
    fgets(items[0].name, sizeof(items[0].name), stdin);
    items[0].name[strcspn(items[0].name, "\n")] = '\0';
    printf("Enter the category:");
    fgets(items[0].category, sizeof(items[0].category), stdin);
    items[0].category[strcspn(items[0].category, "\n")] = '\0';
    printf("Enter the price of item:");
    scanf("%d", &items[0].price);
    printf("Enter the quantity of item:");
    scanf("%d", &items[0].quantity);

    fwrite(items, sizeof(struct crud), 1, fp);
    fprintf(fp_n, "%d:%s\n", items[0].id, items[0].name);
    fclose(fp);
    fclose(fp_n);
}
void view(void)
{
    FILE *fp;
    struct crud items[100];
    fp = fopen("items.dat", "rb");
    if (fp == NULL)
    {
        printf("File Error");
        return;
    }
    if (isEmpty(fp))
        return;
    // size_t n = fread(items, sizeof(struct crud), 10, fp);
    // for (int i = 0; i < n; i++)
    // {
    //     printf("ID:%d,Name:%s,Cattegory:%s,Price:%d,Quantity:%d\n", items[i].id, items[i].name, items[i].category,
    //            items[i].price, items[i].quantity);
    // }

    // while ((fread(&items, sizeof(struct crud), 1, fp)) == 1)
    // {
    //     printf("ID:%d,Name:%s,Cattegory:%s,Price:%d,Quantity:%d\n", items.id, items.name, items.category,
    //            items.price, items.quantity);
    // }
    size_t n;
    while ((n = fread(items, sizeof(struct crud), 10, fp)) > 0)
    {
        for (int i = 0; i < n; i++)
        {
            printf("ID:%d,Name:%s,Category:%s,Price:%d,Quantity:%d\n", items[i].id, items[i].name, items[i].category,
                   items[i].price, items[i].quantity);
        }
    }
    fclose(fp);
}
void ind(void)
{
    FILE *ind;
    struct crud index;
    ind = fopen("index.txt", "r");
    if (ind == NULL)
    {
        printf("File Error");
        return;
    }
    if (isEmpty(ind))
        return;
    while (fscanf(ind, "%d:%19[^\n]\n", &index.id, index.name) == 2)
        printf("%d:%s\n", index.id, index.name);
    fclose(ind);
}
void update(void)
{
    int s_id, found = 0, choice;
    FILE *fp, *fp_n;

    struct crud items;
    fp = fopen("items.dat", "rb");
    fp_n = fopen("items_n.dat", "wb");

    if (fileOpenError(fp, fp_n))
    {
        remove("items_n.dat");
        return;
    }
    printf("Enter the id of the item to update:");
    scanf("%d", &s_id);

    while ((fread(&items, sizeof(struct crud), 1, fp)) == 1)
    {

        if (items.id == s_id)
        {
            found = 1;
            printf("Item found\n");
            printf("Enter new price for the %s", items.name);
            scanf("%d", &items.price);
            printf("ID:%d,Name:%s,Category:%s,Price:%d,Quantity:%d\n", items.id, items.name, items.category,
                   items.price, items.quantity);
        }
        fwrite(&items, sizeof(struct crud), 1, fp_n);
    }
    fclose(fp);
    fclose(fp_n);
    if (found == 0)
    {
        remove("items_n.dat");
        printf("Item not found\n");
        return;
    }
    remove("items.dat");
    rename("items_n.dat", "items.dat");
}
void delete(void)
{
    int s_id, found = 0;
    FILE *fp, *fp_n, *ind, *ind_n;
    struct crud items;

    fp = fopen("items.dat", "rb");
    fp_n = fopen("items_n.dat", "wb");
    ind = fopen("index.txt", "r+");
    ind_n = fopen("index_n.txt", "w");
    if (fp == NULL || fp_n == NULL || ind == NULL || ind_n == NULL)
    {
        printf("File Error");
        if (fp != NULL)
            fclose(fp);
        if (fp_n != NULL)
        {
            fclose(fp_n);
            remove("items_n.dat");
        }
        if (ind != NULL)
            fclose(ind);
        if (ind_n != NULL)
        {
            fclose(ind_n);
            remove("index_n.txt");
        }
        return;
    }

    printf("Enter the id of the item to delete:");
    scanf("%d", &s_id);
    while ((fread(&items, sizeof(struct crud), 1, fp)) == 1)
    {

        if (items.id == s_id)
        {
            found = 1;
            printf("Item deleted\n");
            continue;
        }
        fwrite(&items, sizeof(struct crud), 1, fp_n);
    }
    fclose(fp);
    fclose(fp_n);

    if (found == 0)
    {
        remove("items_n.dat");
        fclose(ind);
        fclose(ind_n);
        remove("index_n.txt");
        printf("Item not found\n");
        return;
    }
    remove("items.dat");
    rename("items_n.dat", "items.dat");
    while (fscanf(ind, "%d:%19[^\n]", &items.id, items.name) == 2)
    {
        if (items.id != s_id)
            fprintf(ind_n, "%d:%s\n", items.id, items.name);
    }
    fclose(ind);
    fclose(ind_n);

    if (remove("index.txt") != 0)
    {
        perror("Remove failed");
    }
    rename("index_n.txt", "index.txt");
}