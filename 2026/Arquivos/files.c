#include <stdio.h>

int main()
{
    char palavra [] = "Meu texto";

    FILE * file = fopen("file.txt", "wb");
    
    fprintf(file, "Meu texto\n");

    fclose(file);

    return 0;
}
