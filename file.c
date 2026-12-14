#include "file.h"

int isEmpty(FILE *fp)
{
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) == 0)
    {
        printf("FIle is empty\n");
        fclose(fp);
        return 1;
    }
    rewind(fp);
    return 0;
}
int fileOpenError(FILE *fp, FILE *fp_n)
{
    if (fp == NULL || fp_n == NULL)
    {
        printf("File Error");
        if (fp != NULL)
            fclose(fp);
        if (fp_n != NULL)
            fclose(fp_n);
        return 1;
    }
    return 0;
}