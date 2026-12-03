#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

typedef struct
{
    char name[50];
    char phone[12];
} Contato;

typedef struct
{
    char name[50];
    int size;
    Contato *contacts;
} Agenda;

void imprimeAgendaeContatos(Agenda *agenda, int *tam)
{
    int cont = 0;
    if (*tam == 0)
    {
        return;
    }

    printf("--- Agenda ---\n");
    do
    {
        printf("Nome da Agenda: %s\n", agenda->name);
        Contato *backup = agenda->contacts;
        for (size_t i = 0; i < agenda->size; i++)
        {
            printf("Nome: %s\n", backup->name);
            printf("Telefone: %s\n", backup->phone);
            backup++;
            printf("-----\n");
        }
        agenda++;
        printf("-----\n");
    } while (++cont < *tam);
}

void lerContato(Contato *contato)
{
    if (contato == NULL)
    {
        return;
    }

    printf("Informe o nome:\n");
    scanf(" %49[^\n]", contato->name);

    printf("Informe o telefone:\n");
    scanf(" %11[^\n]", contato->phone);
}

void criarContatoNaAgenda(Agenda *agendas)
{
    printf("Tamanho da agenda: %d\n", agendas->size);
    if (agendas->size == 0)
    {
        Contato *contato = malloc(sizeof(Contato));
        agendas->contacts = contato;
    }
    else
    {
        Contato *backup = realloc(agendas->contacts, (agendas->size + 1) * sizeof(Contato));
        if (backup == NULL)
        {
            exit(-1);
        }
        agendas->contacts = backup;
    }

    agendas->size++;
}

void adicionarNovoContato(Agenda *agendas)
{
    criarContatoNaAgenda(agendas);

    Contato *contatoNovo = agendas->contacts + (agendas->size - 1);
    lerContato(contatoNovo);
}

int main()
{
    int sizeAgendas = 1;
    int tamanhoAgenda = 1;
    Agenda *agendas = malloc(sizeAgendas * sizeof(Agenda));

    printf("Informe o nome da agenda:\n");
    scanf(" %49[^\n]", agendas->name);
    agendas->size = 0;

    printf("Add Contato 1\n");
    adicionarNovoContato(agendas);
    imprimeAgendaeContatos(agendas, &tamanhoAgenda);

    printf("Add Contato 2\n");
    adicionarNovoContato(agendas);
    imprimeAgendaeContatos(agendas, &tamanhoAgenda);

    printf("Add Contato 3\n");
    adicionarNovoContato(agendas);
    imprimeAgendaeContatos(agendas, &tamanhoAgenda);

    printf("Add Contato 4\n");
    adicionarNovoContato(agendas);
    imprimeAgendaeContatos(agendas, &tamanhoAgenda);
}