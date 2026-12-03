#include <stdio.h>
#include <stdlib.h>

// Argumento[1]: 1 para soma, 2 para subtracao
// Argumento[2]: número 1
// Argumento[3]: número 2
int main(int contadorArgumentos, char *valorArgumentos[])
{
    int operacao;
    printf("--- Lista de Argumentos ---\n");
    for (size_t i = 0; i < contadorArgumentos; i++)
    {
        printf("%s\n", valorArgumentos[i]);
    }

    if (contadorArgumentos == 1)
    {
        printf("Exibir menu de opções\n");
    }
    else
    {
        int num1, num2;
        if (contadorArgumentos == 2)
        {
            operacao = atoi(valorArgumentos[1]);
            if (operacao != 1 && operacao != 2)
            {
                printf("Operação Inválida!\n");
                return -1;
            }
            else
            {
                printf("Informe os números 1 e 2:\n");
                scanf("%d %d", &num1, &num2);
                if (operacao == 1)
                {
                    printf("A soma dos números %d e %d é: %d.\n",
                           num1, num2, num1 + num2);
                }
                else
                {
                    printf("A subtração dos números %d e %d é: %d.\n",
                           num1, num2, num1 - num2);
                }
            }
        }
        else if (contadorArgumentos == 4)
        {
            operacao = atoi(valorArgumentos[1]);
            if (operacao != 1 && operacao != 2)
            {
                printf("Operação Inválida!\n");
                return -1;
            }

            num1 = atoi(valorArgumentos[2]);
            num2 = atoi(valorArgumentos[3]);

            if (operacao == 1)
            {
                printf("A soma dos números %d e %d é: %d.\n",
                       num1, num2, num1 + num2);
            }
            else
            {
                printf("A subtração dos números %d e %d é: %d.\n",
                       num1, num2, num1 - num2);
            }
        } else {
            printf("Numero de argumentos inválido. Exibir ajuda!\n");
        }
    }
}