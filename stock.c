#include <stdio.h>
#include "struct.h"
#include "stock.h"
#include "file.h"

void addStock()
{
    int s_id, found = 0, add;
    FILE *fp, *fp_n;
    struct crud items;
    fp = fopen("items.dat", "rb");
    fp_n = fopen("items_n.dat", "wb");

    if (fileOpenError(fp, fp_n))
    {
        remove("items_n.dat");
        return;
    }
    printf("Enter the id of the item to add:");
    scanf("%d", &s_id);
    while ((fread(&items, sizeof(struct crud), 1, fp)) == 1)
    {
        if (items.id == s_id)
        {
            found = 1;
            printf("Item found\n");
            printf("How much stock should be add of %s", items.name);
            scanf("%d", &add);
            if (add <= 0)
            {
                printf("Enter a valid number:");
                fclose(fp);
                fclose(fp_n);
                remove("items_n.dat");
                return;
            }
            items.quantity += add;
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

void sellStock()
{
    int s_id, found = 0, sell;
    FILE *fp, *fp_n;
    struct crud items;
    fp = fopen("items.dat", "rb");
    fp_n = fopen("items_n.dat", "wb");

    if (fileOpenError(fp, fp_n))
    {
        remove("items_n.dat");
        return;
    }
    printf("Enter the id of the item to sell:");
    scanf("%d", &s_id);
    while ((fread(&items, sizeof(struct crud), 1, fp)) == 1)
    {
        if (items.id == s_id)
        {
            found = 1;
            printf("Item Found\n");
            printf("How much stock should be sell of %s", items.name);
            scanf("%d", &sell);
            if (sell <= 0 || sell > items.quantity)
            {
                printf("Enter a valid number:");
                fclose(fp);
                fclose(fp_n);
                remove("items_n.dat");
                return;
            }
            items.quantity -= sell;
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