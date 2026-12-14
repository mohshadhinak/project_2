#include <stdio.h>
#include "crud.h"
#include "stock.h"
#include "sort.h"
#include "search.h"
void menu()
{
    int ch;
    void (*ptr[10])(void) = {add, view, ind, update, delete, addStock, sellStock, bubble_sort, linearSearch, binarySearch};
    while (1)
    {
        printf("\nXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n1.ADD ITEM\n2.VIEW ALL ITEM\n3.VIEW INDEX\n4.UPDATE ITEM\n5.DELETE FILM\n6.ADD STOCK\n7.SELL STOCK\n8.SORT\n9.LINEAR SEARCH\n10.BINARY SEARCH\n11.EXIT\nENTER YOUR CHOICE:");
        int result = scanf(" %d", &ch);
        if (result != 1)
        {
            printf("Not a number\n");
            return;
        }
        if (ch == 11)
        {
            printf("Exiting\n");
            break;
        }
        if (ch < 1 || ch > 10)
        {
            printf("Invalid choice");
            continue;
        }
        ch--;
        ptr[ch]();
    }
}

int main()
{
    menu();
    return 0;
}