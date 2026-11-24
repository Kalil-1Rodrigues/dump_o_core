#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estruturas com tamanhos proximos para ilustrar a reutilizacao de blocos na Heap
typedef struct {
    char titulo[32];
    char conteudo[64];
} Nota;

typedef struct {
    char username[32];
    int  is_admin;
    char token[60];
} PerfilUsuario;

static Nota *nota_atual = NULL;
static PerfilUsuario *perfil_atual = NULL;

static void criar_nota(void) {
    if (nota_atual != NULL) {
        free(nota_atual);
        nota_atual = NULL;
    }

    nota_atual = (Nota *)malloc(sizeof(Nota));
    if (nota_atual == NULL) return;

    strncpy(nota_atual->titulo, "Anotacao Privada", sizeof(nota_atual->titulo) - 1);
    nota_atual->titulo[sizeof(nota_atual->titulo) - 1] = '\0';

    printf("Digite o texto da nota: ");
    if (fgets(nota_atual->conteudo, sizeof(nota_atual->conteudo), stdin)) {
        nota_atual->conteudo[strcspn(nota_atual->conteudo, "\n")] = '\0';
    }
    printf("[OK] Nota salva na memoria.\n");
}

static void apagar_nota(void) {
    if (nota_atual == NULL) {
        printf("[AVISO] Nenhuma nota ativa para remover.\n");
        return;
    }

    free(nota_atual);
    // Mitigacao essencial: anular o ponteiro imediatamente apos liberar a memoria
    nota_atual = NULL;
    printf("[OK] Nota apagada com seguranca.\n");
}

static void criar_perfil(void) {
    if (perfil_atual != NULL) {
        free(perfil_atual);
        perfil_atual = NULL;
    }

    perfil_atual = (PerfilUsuario *)malloc(sizeof(PerfilUsuario));
    if (perfil_atual == NULL) return;

    strncpy(perfil_atual->username, "operador_local", sizeof(perfil_atual->username) - 1);
    perfil_atual->username[sizeof(perfil_atual->username) - 1] = '\0';
    perfil_atual->is_admin = 0;

    printf("[OK] Perfil de usuario alocado na Heap.\n");
}

static void ler_nota(void) {
    // Verificacao obrigatoria antes de desreferenciar o ponteiro
    if (nota_atual == NULL) {
        printf("[BLOQUEADO] Nenhuma nota disponivel na memoria.\n");
        return;
    }

    printf("\n--- %s ---\n%s\n", nota_atual->titulo, nota_atual->conteudo);
}

int main(void) {
    int opcao = -1;

    while (opcao != 0) {
        printf("\n=== SECRET NOTES ===\n");
        printf("1 - Criar nota\n");
        printf("2 - Ler nota\n");
        printf("3 - Apagar nota\n");
        printf("4 - Criar perfil de usuario\n");
        printf("0 - Sair\n");
        printf("Opcao: ");

        if (scanf("%d", &opcao) != 1) break;
        getchar(); // Limpa o '\n' residual do buffer

        switch (opcao) {
            case 1: criar_nota(); break;
            case 2: ler_nota(); break;
            case 3: apagar_nota(); break;
            case 4: criar_perfil(); break;
            case 0: printf("Encerrando...\n"); break;
            default: printf("Opcao invalida.\n"); break;
        }
    }

    // Limpeza final de recursos
    free(nota_atual);
    nota_atual = NULL;
    free(perfil_atual);
    perfil_atual = NULL;

    return 0;
}
