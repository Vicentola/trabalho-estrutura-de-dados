#include <stdio.h>
#include <string.h>

#define MAX 100 // alocacao estatica
#define NUM_FILMES 5

typedef struct
{
    char nomeFilme[50];
    int sala;
    char horario[10];
    float preco;
} Ingresso;

typedef struct
{
    Ingresso ingressos[MAX];
    int inicio, fim, tamanho;
} FilaCircular; // novo tipo como int, char, etc...

typedef struct
{
    Ingresso ingressos[MAX];
    int topo;
} Pilha;

Ingresso catalogoFilmes[NUM_FILMES] = {
    {"A volta Dos que nao foram", 1, "14:00", 25.50},
    {"A lenda do careca cabeludo", 2, "16:30", 22.00},
    {"BOB Marley, em busca da verdinha sagrada", 3, "19:00", 20.00},
    {"As lindas trancas do rei careca", 4, "15:45", 18.50},
    {"Poeira em auto mar", 5, "21:15", 28.00}};

void exibirFilmes()
{
    printf("\n=== FILMES EM CARTAZ ===\n");
    for (int i = 0; i < NUM_FILMES; i++)
    {
        printf("%d. %s - Sala %d - %s - R$%.2f\n",
               i + 1, catalogoFilmes[i].nomeFilme, catalogoFilmes[i].sala,
               catalogoFilmes[i].horario, catalogoFilmes[i].preco);
    }
}

// funcoes fila circular
void inicializarFila(FilaCircular *f)
{
    f->inicio = 0;  // coemco
    f->fim = -1;    // vazia
    f->tamanho = 0; // n elementos atualmente
}

int enfileira(FilaCircular *f, Ingresso ing)
{
    if (f->tamanho == MAX)       // verifica se a fila esta cheia e ao mesmo tempo impede overflow
        return 0;                
    f->fim = (f->fim + 1) % MAX; // add elementos a fila vazia, uso de wraparound
    f->ingressos[f->fim] = ing;
    f->tamanho++;
    return 1;
}

int desenfileira(FilaCircular *f, Ingresso *ing)
{                                                                                               // fifo -- "firtst in first out"
    if (f->tamanho == 0)
        return 0;
    *ing = f->ingressos[f->inicio];    // priemiro elemneto da fila
    f->inicio = (f->inicio + 1) % MAX; // vai pra proxima nova posicao da fila
    f->tamanho--;
    return 1;
}


// funcoes da pilha
void inicializarPilha(Pilha *p)
{
    p->topo = -1;
}

int empilha(Pilha *p, Ingresso ing)
{
    if (p->topo == MAX - 1)
        return 0; // verifica se a pilha esta  cheia
    p->ingressos[p->topo] = ing; // add ingressoas oa topo da pilha
    p->topo++;     
    return 1;
}
// dados saem, usa ponteiro
int desempilha(Pilha *p, Ingresso *ing)
{                                                                 // lifo -- "last in first out"
    if (p->topo == -1)
        return 0;                 // verifica pilha vazia
    *ing = p->ingressos[p->topo]; // ultimo ingresso add
    p->topo--;
    return 1;
}

//  exibir estado atual do cinema
void exibirEstado(FilaCircular *f, Pilha *p)
{
    printf("\n--- Estado Atual ---\n");
    printf("Clientes na fila: %d\n", f->tamanho); // mostra quantos clientes estao na fila
    printf("Ingressos disponíveis: %d\n", p->topo + 1);
}

void menu()
{
    printf("\n=== Cine-Framboesa ===\n");
    printf("1. Adicionar cliente à fila\n");
    printf("2. Vender ingresso (atender cliente)\n");
    printf("3. Adicionar ingressos à pilha\n");
    printf("4. Exibir filmes em cartaz\n");
    printf("5. Exibir estado atual\n");
    printf("6. Sair\n");
    printf("Escolha: ");
}

int main()
{
    FilaCircular fila;
    Pilha pilha;
    inicializarFila(&fila);
    inicializarPilha(&pilha);
    int opcao, escolha;

    do
    {
        menu();
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1: // add cliente à fila
            exibirFilmes();
            printf("Escolha o filme (1-%d): ", NUM_FILMES);
            scanf("%d", &escolha);
            if (escolha >= 1 && escolha <= NUM_FILMES)
            {
                if (enfileira(&fila, catalogoFilmes[escolha - 1]))
                    printf("Cliente adicionado à fila para: %s\n", catalogoFilmes[escolha - 1].nomeFilme);
                else
                    printf("Fila cheia!\n");
            }
            else
            {
                printf("Escolha inválida!\n");
            }
            break;

        case 2: // vender ingresso
            if (fila.tamanho == 0)
            {
                printf("Não há clientes na fila!\n");
            }
            else if (pilha.topo == -1)
            {
                printf("Não há ingressos disponíveis!\n");
            }
            else
            {
                Ingresso clienteAtendido, ingressoVendido;

                desenfileira(&fila, &clienteAtendido); // "cliente ja foi atendido sai da fila"
                desempilha(&pilha, &ingressoVendido);  // "ingresso vendido sai da pilha"

                printf("Venda realizada com sucesso!\n");
                printf("Cliente atendido: %s\n", clienteAtendido.nomeFilme);
                printf("Ingresso entregue: %s, Sala %d, %s\n",
                       ingressoVendido.nomeFilme, ingressoVendido.sala,
                       ingressoVendido.horario);
            }
            break;

        case 3: // add ingressos à pilha
            exibirFilmes();
            printf("Escolha o filme para adicionar ingressos (1-%d): ", NUM_FILMES);
            scanf("%d", &escolha);
            if (escolha >= 1 && escolha <= NUM_FILMES)
            {
                int quantidade;
                printf("Quantos ingressos adicionar? ");
                scanf("%d", &quantidade);

                int adicionados = 0;
                for (int i = 0; i < quantidade; i++)
                {
                    if (empilha(&pilha, catalogoFilmes[escolha - 1]))
                    {
                        adicionados++;
                    }
                    else
                    {
                        printf("Pilha cheia! Só foi possível adicionar %d ingressos.\n", adicionados);
                        break;
                    }
                }
                if (adicionados == quantidade)
                {
                    printf("%d ingressos de %s adicionados à pilha.\n", quantidade, catalogoFilmes[escolha - 1].nomeFilme);
                }
            }
            else
            {
                printf("Escolha inválida!\n");
            }
            break;

        case 4: // exibir filmes em cartaz
            exibirFilmes();
            break;

        case 5: // exibir estado atual
            exibirEstado(&fila, &pilha);
            break;

        case 6:
            printf("Saindo...\n");
            break;

        default:
            printf("Opção inválida!\n");
        }
    } while (opcao != 6);

    return 0;
}