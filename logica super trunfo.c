#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CARTAS 2
#define TAM_NOME 50
#define TAM_ESTADO 3

typedef struct {
    char estado[TAM_ESTADO];
    int codigo;
    char nome[TAM_NOME];
    long populacao;
    float area;
    long pib;
    int pontos_turisticos;
    float densidade; // Calculada automaticamente
} Carta;

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void cadastrarCarta(Carta *carta, int numero) {
    printf("\n=== Cadastro da Carta %d ===\n", numero);
    
    printf("Estado (sigla): ");
    scanf("%2s", carta->estado);
    limparBuffer();
    
    printf("Código: ");
    scanf("%d", &carta->codigo);
    limparBuffer();
    
    printf("Nome da cidade: ");
    fgets(carta->nome, TAM_NOME, stdin);
    carta->nome[strcspn(carta->nome, "\n")] = '\0';
    
    printf("População: ");
    scanf("%ld", &carta->populacao);
    
    printf("Área (km²): ");
    scanf("%f", &carta->area);
    
    printf("PIB: ");
    scanf("%ld", &carta->pib);
    
    printf("Pontos turísticos: ");
    scanf("%d", &carta->pontos_turisticos);
    limparBuffer();
    
    // Calcular densidade populacional
    if (carta->area > 0) {
        carta->densidade = carta->populacao / carta->area;
    } else {
        carta->densidade = 0;
    }
}

void exibirCarta(Carta carta, int numero) {
    printf("\n=== Carta %d ===\n", numero);
    printf("Estado: %s\n", carta.estado);
    printf("Código: %d\n", carta.codigo);
    printf("Cidade: %s\n", carta.nome);
    printf("População: %ld\n", carta.populacao);
    printf("Área: %.2f km²\n", carta.area);
    printf("Densidade: %.2f hab/km²\n", carta.densidade);
    printf("PIB: %ld\n", carta.pib);
    printf("Pontos turísticos: %d\n", carta.pontos_turisticos);
}

void compararPorAtributo(Carta c1, Carta c2, int opcao) {
    char *atributos[] = {
        "POPULAÇÃO", "ÁREA", "DENSIDADE POPULACIONAL", 
        "PIB", "PONTOS TURÍSTICOS"
    };
    
    printf("\n=== Comparando por %s ===\n", atributos[opcao - 1]);
    
    switch (opcao) {
        case 1: // População
            if (c1.populacao > c2.populacao) {
                printf("Vencedor: %s (%s) com %ld habitantes\n", 
                       c1.nome, c1.estado, c1.populacao);
            } else if (c2.populacao > c1.populacao) {
                printf("Vencedor: %s (%s) com %ld habitantes\n", 
                       c2.nome, c2.estado, c2.populacao);
            } else {
                printf("Empate! Ambas têm %ld habitantes\n", c1.populacao);
            }
            break;
            
        case 2: // Área
            if (c1.area > c2.area) {
                printf("Vencedor: %s (%s) com %.2f km²\n", 
                       c1.nome, c1.estado, c1.area);
            } else if (c2.area > c1.area) {
                printf("Vencedor: %s (%s) com %.2f km²\n", 
                       c2.nome, c2.estado, c2.area);
            } else {
                printf("Empate! Ambas têm %.2f km²\n", c1.area);
            }
            break;
            
        case 3: // Densidade populacional (menor vence)
            if (c1.densidade < c2.densidade) {
                printf("Vencedor: %s (%s) com densidade de %.2f hab/km²\n", 
                       c1.nome, c1.estado, c1.densidade);
            } else if (c2.densidade < c1.densidade) {
                printf("Vencedor: %s (%s) com densidade de %.2f hab/km²\n", 
                       c2.nome, c2.estado, c2.densidade);
            } else {
                printf("Empate! Ambas têm densidade de %.2f hab/km²\n", c1.densidade);
            }
            break;
            
        case 4: // PIB
            if (c1.pib > c2.pib) {
                printf("Vencedor: %s (%s) com PIB de %ld\n", 
                       c1.nome, c1.estado, c1.pib);
            } else if (c2.pib > c1.pib) {
                printf("Vencedor: %s (%s) com PIB de %ld\n", 
                       c2.nome, c2.estado, c2.pib);
            } else {
                printf("Empate! Ambas têm PIB de %ld\n", c1.pib);
            }
            break;
            
        case 5: // Pontos turísticos
            if (c1.pontos_turisticos > c2.pontos_turisticos) {
                printf("Vencedor: %s (%s) com %d pontos turísticos\n", 
                       c1.nome, c1.estado, c1.pontos_turisticos);
            } else if (c2.pontos_turisticos > c1.pontos_turisticos) {
                printf("Vencedor: %s (%s) com %d pontos turísticos\n", 
                       c2.nome, c2.estado, c2.pontos_turisticos);
            } else {
                printf("Empate! Ambas têm %d pontos turísticos\n", c1.pontos_turisticos);
            }
            break;
            
        default:
            printf("Opção inválida!\n");
    }
}

void mostrarMenu() {
    printf("\n=== MENU DE COMPARAÇÃO ===\n");
    printf("1. Comparar por População\n");
    printf("2. Comparar por Área\n");
    printf("3. Comparar por Densidade Populacional\n");
    printf("4. Comparar por PIB\n");
    printf("5. Comparar por Pontos Turísticos\n");
    printf("0. Sair\n");
    printf("Escolha uma opção: ");
}

int main() {
    Carta cartas[MAX_CARTAS];
    int opcao;
    
    printf("=== SUPER TRUNFO - PAÍSES ===\n");
    printf("=== NÍVEL AVENTUREIRO ===\n\n");
    
    // Cadastrar duas cartas
    for (int i = 0; i < MAX_CARTAS; i++) {
        cadastrarCarta(&cartas[i], i + 1);
    }
    
    // Exibir cartas cadastradas
    for (int i = 0; i < MAX_CARTAS; i++) {
        exibirCarta(cartas[i], i + 1);
    }
    
    // Menu interativo
    do {
        mostrarMenu();
        scanf("%d", &opcao);
        limparBuffer();
        
        if (opcao >= 1 && opcao <= 5) {
            compararPorAtributo(cartas[0], cartas[1], opcao);
        } else if (opcao != 0) {
            printf("Opção inválida! Tente novamente.\n");
        }
        
    } while (opcao != 0);
    
    printf("Obrigado por jogar Super Trunfo - Países!\n");
    
    return 0;
}