#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

FILE *openFile(char *fileName, char *mode)
{
    FILE *file = fopen(fileName, mode);
    if (file == NULL)
    {
        fprintf(stderr, "Erro '%d' ao abrir arquivo '%s'. Mensagem: %s\n", errno, fileName, strerror(errno));
        exit(20);
    }
    return file;
}

// Argumento[1]: arquivo de origem
// Argumento[2]: arquivo de destino
int main(int contadorArgumentos, char *valorArgumentos[])
{
    if (contadorArgumentos != 3)
    {
        printf("Número de argumentos inválido!\nUsage: copia arquivo_de_origem arquivo_de_destino.\n");
        return 10;
    }

    char *nomeArqOrigem = valorArgumentos[1];
    char *nomeArqDestino = valorArgumentos[2];

    FILE *origem = openFile(nomeArqOrigem, "r");
    FILE *destino = openFile(nomeArqDestino, "w");

    char c;
    while ((c = fgetc(origem)) != EOF)
    {
        fputc(c, destino);
    }

    printf("Copia do arquivo '%s' para o arquivo '%s' realizada com sucesso.\n", nomeArqOrigem, nomeArqDestino);
}