#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

typedef struct
{
    int id;
    int idade;
    char nome[50];
} Pessoa;

void listar(Pessoa *pessoa, int quantidade);
void listarPessoa(Pessoa *pessoa);
void lerValorNumerico(int *numero);

void lerDados(Pessoa *pessoa)
{
    printf("Informe o nome\n");
    scanf(" %49[^\n]", pessoa->nome);
    printf("Informe a idade\n");
    lerValorNumerico(&pessoa->idade);
}

int isListaVazia(int quantidade)
{
    return quantidade == 0;
}

Pessoa *lerArquivo(int *quantidade, int *id)
{
    // FILE *create = fopen("agenda.txt", "a");

    // if (create != NULL)
    // {
    //     fclose(create);
    // }

    FILE *arquivo = fopen("agenda.txt", "r");
    if (arquivo == NULL)
    {
        fprintf(stderr, "Erro num: %d. Mensagem: %s\n", errno, strerror(errno));
        return NULL;
    }

    int tamanho = 0;
    Pessoa buffer;

    while (fread(&buffer, sizeof(Pessoa), 1, arquivo) > 0)
    {
        if (buffer.id > -1)
        {
            if (buffer.id > *id)
            {
                *id = buffer.id;
            }

            tamanho++;
        }
    }

    if (tamanho == 0)
    {
        return NULL;
    }

    rewind(arquivo);

    Pessoa *novaAgenda = malloc(tamanho * sizeof(Pessoa));
    Pessoa *toRead = novaAgenda;

    while (*quantidade < tamanho && fread(&buffer, sizeof(Pessoa), 1, arquivo) > 0)
    {
        if (buffer.id > -1)
        {
            *toRead = buffer;
            toRead++;
            (*quantidade)++;
        }
    }

    fclose(arquivo);

    if (*quantidade == 0)
    {
        return NULL;
    }
    else
    {
        return novaAgenda;
    }
}

void insereNoArquivo(Pessoa *agenda, int quantidade)
{
    FILE *arquivo = fopen("agenda.txt", "r+");
    if (arquivo == NULL)
    {
        fprintf(stderr, "Erro num: %d. Mensagem: %s\n", errno, strerror(errno));
        exit(1);
    }

    if (agenda != NULL)
    {
        int posicaoEncontrada = -1;
        int cont = 0;
        Pessoa buffer;
        while (cont < quantidade && fread(&buffer, sizeof(Pessoa), 1, arquivo) > 0)
        {
            if (buffer.id == -1)
            {
                posicaoEncontrada = cont;
                break;
            }
        }

        agenda = agenda + (quantidade - 1);

        if (posicaoEncontrada > -1)
        {
            int offset = posicaoEncontrada * sizeof(Pessoa);
            fseek(arquivo, offset, SEEK_SET);
        }
        else
        {
            fseek(arquivo, 0L, SEEK_END);
        }

        fwrite(agenda, sizeof(Pessoa), 1, arquivo);
    }

    fclose(arquivo);
}

void editaPosicaoArquivo(Pessoa *agenda, int indice)
{
    FILE *arquivo = fopen("agenda.txt", "r+");
    if (arquivo == NULL)
    {
        fprintf(stderr, "Erro num: %d. Mensagem: %s\n", errno, strerror(errno));
    }

    if (agenda != NULL)
    {
        int offset = indice * sizeof(Pessoa);
        fseek(arquivo, offset, SEEK_SET);
        fwrite(agenda + indice, sizeof(Pessoa), 1, arquivo);
    }

    fclose(arquivo);
}

void excluirPosicaoArquivo(Pessoa *agenda, int indice)
{
    FILE *arquivo = fopen("agenda.txt", "r+");
    if (arquivo == NULL)
    {
        fprintf(stderr, "Erro num: %d. Mensagem: %s\n", errno, strerror(errno));
    }

    if (agenda != NULL)
    {
        agenda = agenda + indice;

        int offset = indice * sizeof(Pessoa);
        fseek(arquivo, offset, SEEK_SET);

        Pessoa pessoa;
        fread(&pessoa, sizeof(Pessoa), 1, arquivo);
        pessoa.id = -1;

        fseek(arquivo, offset, SEEK_SET);
        fwrite(&pessoa, sizeof(Pessoa), 1, arquivo);
        // fprintf(arquivo, "%d,%d,%s\n", agenda->id, agenda->idade, agenda->nome);
    }

    // fprintf(arquivo, "%d,%d,%s\n", agenda->id, agenda->idade, agenda->nome);

    fclose(arquivo);
}

void gravaArquivo(Pessoa *agenda, int quantidade)
{
    // // Ao invés de apagar e reescrever tudo, alterar apenas o item que foi modificado.
    // FILE *arquivo = fopen("agenda.txt", "w");
    // if (arquivo == NULL)
    // {
    //     fprintf(stderr, "Erro num: %d. Mensagem: %s\n", errno, strerror(errno));
    // }
    // else
    // {
    //     // fseek(arquivo, 0L, indice)
    //     for (int i = 0; i < quantidade; i++)
    //     {
    //         fprintf(arquivo, "%d,%d,%s\n", agenda->id, agenda->idade, agenda->nome);
    //         agenda++;
    //     }

    //     fclose(arquivo);
    // }
}

void lerValorNumerico(int *numero)
{
    int resultado = scanf("%d", numero);

    // Resultado indica quantos %d foram lidos.
    // Se foi lido 0 em resultado, significa que usuário digitou caracteres ao invés de números.
    if (resultado == 0)
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
}

Pessoa *inserir(Pessoa *agenda, int *quantidade, int *id)
{
    if (!isListaVazia(*quantidade))
    {
        Pessoa *resized = realloc(agenda, ((*quantidade + 1) * sizeof(Pessoa)));
        if (resized == NULL)
        {
            printf("Erro ao realocar a agenda.");
            return agenda;
        }
        agenda = resized;
    }
    Pessoa *ultimaPosicao = agenda + *quantidade;

    lerDados(ultimaPosicao);
    (*quantidade)++;
    ultimaPosicao->id = *id;
    (*id)++;
    return agenda;
}

int buscarPorId(Pessoa *agenda, int quantidade, int id)
{
    for (int indice = 0; indice < quantidade; indice++)
    {
        if (agenda->id == id)
        {
            return indice;
        }
        agenda++;
    }
    return -1;
}

int buscarPorNome(Pessoa *agenda, int quantidade, char *nome)
{
    for (int indice = 0; indice < quantidade; indice++)
    {
        if (strcmp(agenda->nome, nome) == 0)
        {
            return indice;
        }
        agenda++;
    }
    return -1;
}

int acoesDeBusca(Pessoa *agenda, int quantidade)
{
    int posicaoEncontrada = -1;
    if (isListaVazia(quantidade))
    {
        printf("Agenda vazia!\n");
        return posicaoEncontrada;
    }
    else
    {
        int opcaoBusca = 0;
        do
        {
            printf("Deseja buscar por 1-Id, 2-Nome, 3-Listar, 4-Voltar?\n");
            lerValorNumerico(&opcaoBusca);

            switch (opcaoBusca)
            {
            case 1:
                printf("Informe um Id para buscar\n");
                int id;
                lerValorNumerico(&id);

                posicaoEncontrada = buscarPorId(agenda, quantidade, id);
                if (posicaoEncontrada != -1)
                {
                    return posicaoEncontrada;
                }
                printf("Pessoa com Id '%d' não encontrada!\n", id);
                break;
            case 2:
                printf("Informe um Nome para buscar\n");
                char nome[50];
                scanf(" %49[^\n]", nome);
                posicaoEncontrada = buscarPorNome(agenda, quantidade, nome);
                if (posicaoEncontrada != -1)
                {
                    return posicaoEncontrada;
                }
                printf("Pessoa com Nome '%s' não encontrada!\n", nome);
                break;
            case 3:
                listar(agenda, quantidade);
                break;
            case 4:
                break;
            default:
                printf("Opção Inválida!\n");
                break;
            }

        } while (opcaoBusca != 4);
    }
    return posicaoEncontrada;
}

void editar(Pessoa *agenda, int quantidade, int *posicaoEncontrada)
{
    *posicaoEncontrada = acoesDeBusca(agenda, quantidade);
    if (*posicaoEncontrada != -1)
    {
        Pessoa *pessoaEncontrada = agenda + *posicaoEncontrada;
        listarPessoa(pessoaEncontrada);
        lerDados(pessoaEncontrada);
        printf("\n--- Pessoa Editada com Sucesso! ---\n");
    }
}

Pessoa *moverElementosAposExcluido(Pessoa *agenda, int *quantidade, int posicaoEncontrada)
{
    Pessoa *registrosMovidos = agenda + posicaoEncontrada;
    for (int i = posicaoEncontrada; i < *quantidade - 1; i++)
    {
        *registrosMovidos = *(registrosMovidos + 1);
        registrosMovidos++;
        posicaoEncontrada++;
    }
    (*quantidade)--;

    if (*quantidade > 0)
    {
        registrosMovidos = realloc(agenda, (*quantidade) * sizeof(Pessoa));
    }

    if (registrosMovidos == NULL)
    {
        printf("Erro ao realocar agenda após exclusão!\n");
        exit(1);
    }
    return registrosMovidos;
}

Pessoa *excluir(Pessoa *agenda, int *quantidade, int *indice)
{
    *indice = acoesDeBusca(agenda, *quantidade);

    if (*indice > -1)
    {
        Pessoa *mover = agenda + *indice;
        for (int count = (*indice); count < *quantidade - 1; count++)
        {
            *mover = *(mover + 1);
            mover++;
        }
        (*quantidade)--;

        if (*quantidade == 0)
        {
            return agenda;
        }

        Pessoa *paraRealocar = agenda;
        paraRealocar = realloc(agenda, (*quantidade) * sizeof(Pessoa));
        if (paraRealocar == NULL)
        {
            printf("Não foi possível ajustar o tamanho da agenda!");
            exit(1);
        }

        return paraRealocar;
    }
    return agenda;
}

void listarPessoa(Pessoa *pessoa)
{
    printf("Id: %d. Idade: %d. Nome: %s\n", pessoa->id, pessoa->idade, pessoa->nome);
}

void listar(Pessoa *pessoa, int quantidade)
{
    if (isListaVazia(quantidade))
    {
        printf("Agenda vazia!\n");
    }
    else
    {
        printf("--- Exibindo itens da agenda ---\n");
        for (int i = 0; i < quantidade; i++)
        {
            listarPessoa(pessoa);
            pessoa++;
        }
        printf("\n------------------------------\n");
    }
}

void menu()
{
    int opcao;
    Pessoa *agenda = malloc(sizeof(Pessoa));

    if (agenda == NULL)
    {
        printf("Erro ao criar a agenda!\n");
        exit(1);
    }

    int quantidade = 0;
    int id = 1;
    int indice = -1;

    Pessoa *lido = lerArquivo(&quantidade, &id);

    if (lido != NULL)
    {
        agenda = lido;
        id++;
    }

    if (id == -1)
    {
        /* code */
    }

    do
    {
        printf("------------ Agenda ------------\n");
        printf("1-Inserir\n");
        printf("2-Excluir\n");
        printf("3-Editar\n");
        printf("4-Listar\n");
        printf("5-Sair\n");

        printf("Digite a opção\n");
        lerValorNumerico(&opcao);

        switch (opcao)
        {
        case 1:
            printf("Inserir\n");
            agenda = inserir(agenda, &quantidade, &id);
            printf("Pessoa Inserida com Sucesso!\n");
            insereNoArquivo(agenda, quantidade);
            break;
        case 2:
            printf("Excluir\n");
            agenda = excluir(agenda, &quantidade, &indice);
            if (indice > -1)
            {
                excluirPosicaoArquivo(agenda, indice);
            }
            break;
        case 3:
            printf("Editar\n");
            editar(agenda, quantidade, &indice);

            if (indice > -1)
            {
                editaPosicaoArquivo(agenda, indice);
            }
            break;
        case 4:
            printf("Listar\n");
            listar(agenda, quantidade);
            break;
        case 5:
            printf("Sair\n");
            opcao = 5;
            break;
        default:
            printf("Opção Inválida!\n");
            opcao = -1;
            break;
        }
    } while (opcao != 5);
}

int main()
{
    menu();
    return 0;
}