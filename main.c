#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Definimos um limite de 100 períodos para evitar o uso de ponteiros e malloc
#define MAX_PERIODOS 100

void limparBuffer(){
    int c;
    while(c != '\n'){
        c = getchar();
    }
}

int validarInteiro(char comando[]){
    char *inteiro_string;
    int inteiro;
    inteiro_string = malloc(sizeof(inteiro_string));
    if(inteiro_string == NULL){
        printf("> [ERRO!] Houve um problema na validação do inteiro.\n");
        system("pause");
        return -1;
    }

    int verificador;
    do{
        verificador = 0;
        limparBuffer();
        printf("%s", comando);
        scanf("%s", &inteiro_string[0]);
    
        for(int i=0; i < strlen(inteiro_string); i++){
            if(isdigit(inteiro_string[i]) == 0){
                verificador = 1;
                break;
            }
        }
        if(verificador > 0){
            printf("> [ERRO!] Entrada inválida: insira apenas números positivos. ");
            system("pause");
            printf("\n");
        }
        else{
            break;
        }
    } while(1);
    
    inteiro = atoi(inteiro_string);
    free(inteiro_string);
    return inteiro;
}

double validarDouble(char comando[]){
    char *double_string;
    double Double;
    double_string = malloc(sizeof(double_string));
    if(double_string == NULL){
        printf("> [ERRO!] Houve um problema na validação do double.\n");
        system("pause");
        return -1;
    }

    int verificador;
    do{
        verificador = 0;
        limparBuffer();
        printf("%s", comando);
        scanf("%s", &double_string[0]);
    
        for(int i=0; i < strlen(double_string); i++){
            if(isalpha(double_string[i])){
                verificador = 1;
                break;
            }
        }
        if(verificador > 0){
            printf("> [ERRO!] Entrada inválida: insira apenas números positivos. ");
            system("pause");
            printf("\n");
        }
        else{
            break;
        }
    } while(1);
    
    Double = atof(double_string);
    free(double_string);
    return Double;
}

void calcularVF() {
    int t;
    double i, vp, vf;

    printf("\n--- Valor Futuro (VF) ---\n");

    t = validarInteiro("Digite o número de periodos (t): ");
    i = validarDouble("Digite a taxa de juros (i) em decimal (ex: 0.10): ");
    vp = validarDouble("Digite o Valor Presente (VP): R$");
    vf = vp * pow(1 + i, t);
    printf(">> O Valor Futuro (VF) eh: %.2lf\n", vf);
    system("pause");
    system("cls");
}

void calcularVP() {
    int t;
    double i, vf, vp;

    printf("\n--- Valor Presente (VP) ---\n");
    t = validarInteiro("Digite o número de periodos (t): ");
    i = validarDouble("Digite a taxa de juros (i) em decimal (ex: 0.10): ");
    vf = validarDouble("Digite o Valor Futuro (VF): ");
    vp = vf / pow(1 + i, t);
    printf(">> O Valor Presente (VP) eh: %.2lf\n", vp);
    system("pause");
    system("cls");
}

void calcularVPL() {
    int t, j;
    double i, vpl = 0.0;
    double fluxos[MAX_PERIODOS];

    printf("\n--- Valor Presente Liquido (VPL) ---\n");
    t = validarInteiro("Digite o numero total de periodos (max 100): ");
    i = validarDouble("Digite a taxa de desconto em decimal (ex: 0.10): ");
    char comando[55];
    for (j = 0; j <= t; j++) {
        sprintf(comando, "Fluxo de caixa no periodo %d (negativo p/ inicial): ", j);
        fluxos[j] = validarDouble(comando);
        if(j == 0 && fluxos[0] > 0){
            fluxos[0] = fluxos[0]*(-1);
        }
        vpl += fluxos[j] / pow(1 + i, j);
    }
    
    printf(">> O VPL é: %.2lf\n", vpl);
    system("pause");
    system("cls");
}

void calcularPayback() {
    int t, j;
    double fluxos[MAX_PERIODOS];
    double soma = 0.0;
    int periodoPayback = -1;

    printf("\n--- Payback Simples ---\n");
    t = validarInteiro("Digite o numero total de periodos (max 100): ");
    char comando[55];
    for (j = 0; j <= t; j++) {
        sprintf(comando, "Fluxo de caixa no periodo %d (negativo p/ inicial): ", j);
        fluxos[j] = validarDouble(comando);
        if(j == 0 && fluxos[0] > 0){
            fluxos[0] = fluxos[0]*(-1);
        }

        soma += fluxos[j];
        
        // Se a soma ficou positiva pela primeira vez, achamos o payback
        if (soma >= 0 && periodoPayback == -1 && j > 0) {
            periodoPayback = j;
        }
    }
    
    if (periodoPayback != -1) {
        printf(">> O investimento se paga no periodo: %d\n", periodoPayback);
    } else {
        printf(">> O investimento nao se pagou.\n");
    }
    system("pause");
    system("cls");
}

void calcularTIR() {
    int t, j, iteracao;
    double fluxos[MAX_PERIODOS];
    double taxa_min = -0.99, taxa_max = 1.0, taxa_media, vpl;

    printf("\n--- Taxa Interna de Retorno (TIR) ---\n");
    t = validarInteiro("Digite o número de periodos (max 100): ");
    
    char comando[55];
    for (j = 0; j <= t; j++) {
        sprintf(comando, "Fluxo de caixa no periodo %d: ", j);
        fluxos[j] = validarDouble(comando);
    }
        
    
    // Método simplificado de tentativa e erro para achar o VPL zero
    for (iteracao = 0; iteracao < 100; iteracao++) {
        taxa_media = (taxa_min + taxa_max) / 2.0;
        vpl = 0.0;
        
        // Calcula o VPL para a taxa testada
        for (j = 0; j <= t; j++) {
            vpl += fluxos[j] / pow(1.0 + taxa_media, j);
        }
        
        // Ajusta o "chute" da taxa
        if (vpl > 0) {
            taxa_min = taxa_media; 
        } else {
            taxa_max = taxa_media;
        }
    }
    
    printf(">> A TIR estimada é: %.2lf%%\n", taxa_media * 100);
    system("pause");
    system("cls");
}

int main() {
    int opcao;
    
    do {
        printf("\n========================================\n");
        printf("   SISTEMA DE CALCULOS FINANCEIROS\n");
        printf("========================================\n");
        printf("1. Calcular Valor Futuro (VF)\n");
        printf("2. Calcular Valor Presente (VP)\n");
        printf("3. Calcular Valor Presente Liquido (VPL)\n");
        printf("4. Calcular Payback\n");
        printf("5. Calcular Taxa Interna de Retorno (TIR)\n");
        printf("6. Encerrar\n");
        printf("========================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1: calcularVF(); break;
            case 2: calcularVP(); break;
            case 3: calcularVPL(); break;
            case 4: calcularPayback(); break;
            case 5: calcularTIR(); break;
            case 6: printf("\nEncerrando o programa...\n"); break;
            default: printf("\nOpcao invalida!\n");
        }
    } while (opcao != 6);
    
    return 0;
}