/*
 * Projeto: Simple Kanban Board
 * Autor: Daniel Castro
 * Descrição: Gerenciador de tarefas usando Vetores e Arquivos de Texto.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAREFAS 100
#define ARQUIVO "tarefas.txt"

#define VERDE "\033[0;32m"
#define AMARELO "\033[0;33m"
#define VERMELHO "\033[0;31m"
#define AZUL "\033[0;34m"
#define RESET "\033[0m"

#define LIMPAR_TELA system("cls || clear")

typedef struct {
    int id;
    char descricao[100];
    int status; 
} Tarefa;

Tarefa lista[MAX_TAREFAS]; 
int total_tarefas = 0;

void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pausar() {
    printf("\nPressione Enter para continuar...");
    getchar();
}

void salvar_dados() {
    FILE *f = fopen(ARQUIVO, "w"); 
    if (f == NULL) {
        printf(VERMELHO "\n[!] Erro ao salvar arquivo!\n" RESET);
        return;
    }
    
    fprintf(f, "%d\n", total_tarefas);
    for (int i = 0; i < total_tarefas; i++) {
        fprintf(f, "%d;%d;%s\n", lista[i].id, lista[i].status, lista[i].descricao);
    }
    fclose(f);
    printf(VERDE "\n[OK] Dados salvos com sucesso!\n" RESET);
}

void carregar_dados() {
    FILE *f = fopen(ARQUIVO, "r");
    if (f == NULL) {
        printf(AZUL "[!] Nenhum arquivo encontrado. Comecando vazio.\n" RESET);
        return;
    }

    fscanf(f, "%d", &total_tarefas);
    fgetc(f); 
    for (int i = 0; i < total_tarefas; i++) {
        fscanf(f, "%d;%d;%[^\n]", &lista[i].id, &lista[i].status, lista[i].descricao);
        fgetc(f); 
    }
    fclose(f);
    printf(VERDE "[OK] Carregado: %d tarefas.\n" RESET, total_tarefas);
}

void adicionar_tarefa() {
    if (total_tarefas >= MAX_TAREFAS) {
        printf(VERMELHO "\n[!] Limite de tarefas atingido!\n" RESET);
        pausar();
        return;
    }
    
    Tarefa t;
    t.id = total_tarefas + 1;
    t.status = 0; 
    
    printf("\n" AZUL "+------------ NOVA TAREFA ------------+\n" RESET);
    printf("Descricao: ");
    fgets(t.descricao, 100, stdin);
    t.descricao[strcspn(t.descricao, "\n")] = 0;

    if (strlen(t.descricao) == 0) {
        printf(VERMELHO "[!] Descricao nao pode ser vazia!\n" RESET);
        pausar();
        return;
    }

    lista[total_tarefas] = t;
    total_tarefas++;
    printf(VERDE "[OK] Tarefa #%d adicionada!\n" RESET, t.id);
    pausar();
}

void mover_tarefa() {
    int id;
    
    printf("\n" AZUL "+----------- MOVER TAREFA ------------+\n" RESET);
    printf("ID para avancar: ");
    if (scanf("%d", &id) != 1) {
        printf(VERMELHO "[!] ID invalido!\n" RESET);
        limpar_buffer();
        pausar();
        return;
    }
    limpar_buffer();

    int encontrada = 0;
    for (int i = 0; i < total_tarefas; i++) {
        if (lista[i].id == id) {
            encontrada = 1;
            if (lista[i].status < 2) {
                char *status_antigo[] = {"A FAZER", "FAZENDO", "CONCLUIDO"};
                char *status_novo[] = {"FAZENDO", "CONCLUIDO", "CONCLUIDO"};
                
                printf("Movendo tarefa #%d: ", id);
                printf("%s -> %s\n", status_antigo[lista[i].status], status_novo[lista[i].status]);
                lista[i].status++;
                
                printf(VERDE "[OK] Tarefa movida!\n" RESET);
            } else {
                printf(AMARELO "[!] Tarefa ja concluida!\n" RESET);
            }
            break;
        }
    }
    
    if (!encontrada) {
        printf(VERMELHO "[!] ID nao encontrado.\n" RESET);
    }
    pausar();
}

void remover_tarefa() {
    int id;
    
    printf("\n" AZUL "+---------- REMOVER TAREFA -----------+\n" RESET);
    printf("ID para remover: ");
    if (scanf("%d", &id) != 1) {
        printf(VERMELHO "[!] ID invalido!\n" RESET);
        limpar_buffer();
        pausar();
        return;
    }
    limpar_buffer();

    printf("Tem certeza? (s/n): ");
    char confirmacao;
    scanf("%c", &confirmacao);
    limpar_buffer();
    
    if (confirmacao != 's' && confirmacao != 'S') {
        printf("Cancelado.\n");
        pausar();
        return;
    }

    int encontrada = 0;
    for (int i = 0; i < total_tarefas; i++) {
        if (lista[i].id == id) {
            encontrada = 1;
            for (int j = i; j < total_tarefas - 1; j++) {
                lista[j] = lista[j + 1];
            }
            total_tarefas--;
            printf(VERDE "[OK] Tarefa removida!\n" RESET);
            
            // Reorganiza IDs
            for (int j = 0; j < total_tarefas; j++) {
                lista[j].id = j + 1;
            }
            break;
        }
    }
    
    if (!encontrada) {
        printf(VERMELHO "[!] ID nao encontrado.\n" RESET);
    }
    pausar();
}

void mostrar_quadro() {
    // Símbolos ASCII simples
    char *titulos[] = {VERMELHO "[ A FAZER ]" RESET, 
                       AMARELO "[ FAZENDO ]" RESET, 
                       VERDE "[ CONCLUIDO ]" RESET};
    char *icones[] = {"( )", ">>>", "(X)"};
    int contadores[] = {0, 0, 0};
    
    printf("\n");
    printf(AZUL "+==========================================================+\n");
    printf("|                    MEU QUADRO KANBAN                     |\n");
    printf("+==========================================================+\n" RESET);
    
    for (int i = 0; i < total_tarefas; i++) {
        if (lista[i].status >= 0 && lista[i].status <= 2) {
            contadores[lista[i].status]++;
        }
    }
    
    printf("   " VERMELHO "o A Fazer: %d" RESET " | " AMARELO "o Fazendo: %d" RESET " | " VERDE "o Concluido: %d" RESET "\n",
           contadores[0], contadores[1], contadores[2]);
    printf(AZUL "+==========================================================+\n" RESET);
    
    for (int coluna = 0; coluna < 3; coluna++) {
        printf("\n%s %s\n", icones[coluna], titulos[coluna]);
        printf(AZUL "------------------------------------------------------------\n" RESET);
        
        int tem_item = 0;
        
        for (int i = 0; i < total_tarefas; i++) {
            if (lista[i].status == coluna) {
                printf("  #%03d: %s\n", lista[i].id, lista[i].descricao);
                tem_item = 1;
            }
        }
        if (!tem_item) {
            printf("      (Vazio)\n");
        }
        printf("\n");
    }
    
    printf(AZUL "+==========================================================+\n" RESET);
    printf("   Total: %d/%d\n\n", total_tarefas, MAX_TAREFAS);
}

void mostrar_menu() {
    printf(AZUL "+==========================================+\n");
    printf("|              MENU PRINCIPAL              |\n");
    printf("+==========================================+\n");
    printf("|                                          |\n");
    printf("|  1. [+] Nova Tarefa                      |\n");
    printf("|  2. [>] Avancar Tarefa                   |\n");
    printf("|  3. [x] Remover Tarefa                   |\n");
    printf("|  4. [*] Salvar e Continuar               |\n");
    printf("|  5. [<-] Sair e Salvar                   |\n");
    printf("|                                          |\n");
    printf("+==========================================+\n" RESET);
    printf("\nOpcao: ");
}

int main() {
    carregar_dados();
    int opcao;

    while(1) {
        LIMPAR_TELA;
        mostrar_quadro();
        mostrar_menu();
        
        if (scanf("%d", &opcao) != 1) {
            printf(VERMELHO "\n[!] Opcao invalida!\n" RESET);
            limpar_buffer();
            pausar();
            continue;
        }
        limpar_buffer();

        switch(opcao) {
            case 1: adicionar_tarefa(); break;
            case 2: mover_tarefa(); break;
            case 3: remover_tarefa(); break;
            case 4: salvar_dados(); pausar(); break;
            case 5: 
                salvar_dados(); 
                printf("\n" VERDE "Ate logo!\n" RESET);
                return 0;
            default:
                printf(VERMELHO "\n[!] Opcao invalida!\n" RESET);
                pausar();
        }
    }
    return 0;
}