#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h> //Apenas para pontuação

#include "tabela.h"

//Lê os dados de um arquivo CSV e armazena dinamicamente em um vetor de Processo.
// NomeArquivo Nome do arquivo CSV a ser lido.
// num_registros Ponteiro para um inteiro onde será armazenado o número de registros lidos para uma leitura de linhas dinamica.

Processo *LerDados(char *NomeArquivo, int *num_registros) {
    FILE * fp = fopen(NomeArquivo, "r");

    //verificação de abertura de arquivo para saber se o arquivo selecionado está vazio
    if (fp == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        exit(ERRO);
    }
    
    //mensagem de abertura de arquivo bem sucedida
    printf("O arquivo: \"%s\". Foi aberto com SUCESSO!\n\n", NomeArquivo);

    //inicialização de variaveis
    char linha[1000];
    int capacidade = 0;
    int i = 0;

    //Ponteiro para o vetor de struct tabela com valor NULL para evitar lixo de memória
    Processo *P = NULL;

    // Pular o cabeçalho
    fgets(linha, sizeof(linha), fp);

    // Ler cada linha do arquivo
    while (fgets(linha, sizeof(linha), fp) != NULL) {

        //Alocação de memoria dinâmica, dobrando sua capacidade quando necessário
        if (i >= capacidade) {
            capacidade = capacidade == 0 ? 10 : capacidade * 2;
            P = realloc(P, sizeof(Processo) * capacidade);

        //Verificação de segurança para garantir realocação dinâmica de memória
            if (!P) {
                printf("Erro ao realocar memória.\n");
                fclose(fp);
                exit(ERRO);
            }
        }

    char *inicioString = linha;  // Ponteiro para o início da linha
    char *fimString;
    int campo = 0;
    
    // Loop para extrair tokens separados por ';'
    //Iniciando a leitura caso a linha não esteja vazia

     while (*inicioString != '\0') {

    // Encontrar o próximo ';', aponta para o final do token
    fimString = strchr(inicioString, ';');
    
    // Se não encotrar ';' (retorno NULL do strchr)
        if (fimString == NULL) {
            fimString = inicioString + strlen(inicioString);  // faz o fimString apontar para o fim da string 
        }
    
    // Substituir ';' por '\0' para terminar o token
    *fimString = '\0';

    //verifica se a string é vazia
    int vazio = (inicioString[0] == '\0');
    
    

    //switch para cada campo, convertendo e armazenando no struct
    //Campos com condicionais caso estejam vazias (float = 0.0, int = 0 e string = Vazio)
        switch (campo) {
        case 0:  
        P[i].id_processo = vazio ? 0 : atoll(inicioString) ; break;
        case 1:  
        strncpy(P[i].numero_sigilo, vazio ? "Vazio" : inicioString, sizeof(P[i].numero_sigilo)); break;
        case 2:  
        strncpy(P[i].sigla_grau, vazio ? "Vazio" : inicioString, sizeof(P[i].sigla_grau)); break;
        case 3:  
        strncpy(P[i].procedimento, vazio ? "Vazio" : inicioString, sizeof(P[i].procedimento)); break;
        case 4:  
        strncpy(P[i].ramo_justica, vazio ? "Vazio" : inicioString, sizeof(P[i].ramo_justica)); break;
        case 5:  
        strncpy(P[i].sigla_tribunal, vazio ? "Vazio" : inicioString, sizeof(P[i].sigla_tribunal)); break;
        case 6:  
        P[i].id_tribunal = vazio ? 0 : atoi(inicioString); break;
        case 7:  
        P[i].recurso = atoi(inicioString); break;
        case 8:  
        P[i].id_ultimo_oj = vazio ? 0 : atoi(inicioString); break;
        case 9:  
        strncpy(P[i].dt_recebimento, vazio ? "Vazio" : inicioString, sizeof(P[i].dt_recebimento)); break;
        case 10: 
        P[i].id_ultima_classe = vazio ? 0 : atoi(inicioString); break;
        case 11:
        P[i].flag_violencia_domestica = vazio ? 0 : atoi(inicioString); break;
        case 12: 
        P[i].flag_feminicidio = vazio ? 0 : atoi(inicioString); break;
        case 13: 
        P[i].flag_ambiental = vazio ? 0 : atoi(inicioString); break;
        case 14: 
        P[i].flag_quilombolas = vazio ? 0 : atoi(inicioString); break;
        case 15:
        P[i].flag_indigenas = vazio ? 0 : atoi(inicioString); break;
        case 16: 
        P[i].flag_infancia = vazio ? 0 : atoi(inicioString); break;
        case 17: 
        P[i].decisao = vazio ? 0 : atoi(inicioString); break;
        case 18: 
        strncpy(P[i].dt_resolvido, vazio ? "Vazio" : inicioString, sizeof(P[i].dt_resolvido)); break;
        case 19: 
        P[i].cnm1 = vazio ? 0 : atoi(inicioString); break;
        case 20: 
        P[i].primeirasentm1 = vazio ? 0 : atoi(inicioString); break;
        case 21: 
        P[i].baixm1 = vazio ? 0 : atoi(inicioString); break;
        case 22: 
        P[i].decm1 = vazio ? 0 : atoi(inicioString); break;
        case 23: 
        P[i].mpum1 = vazio ? 0 : atoi(inicioString); break;
        case 24: 
        P[i].julgadom1 = vazio ? 0 : atoi(inicioString); break;
        case 25: 
        P[i].desm1 = vazio ? 0 : atoi(inicioString); break;
        case 26: 
        P[i].susm1 = vazio ? 0 : atoi(inicioString); break;
        default: break;
        }  

        //Segue para o próximo campo
        campo++;

        //Move o ponteiro para o próximo caractere após o ';'
        inicioString = fimString + 1;
        }

        i++;
    }

    //Boa pratica de fechar o arquivo :)
    fclose(fp);

    //retorna o número de registros lidos para o ponteiro num_registros, para uso na main.
    // num_registros recebe o valor de i que segue o limite de capacidade para uma leitura de linhas dinamica
    if (num_registros) *num_registros = i;

    return P;
}

//----------------------------------------------------------------------------------------------------------------------
// Questão 2)
    //função para determinar o id do último órgão julgador a partir do id do processo
    int ID_UltimoJulgador (const Processo *F, int num_registros){

        long long id_processo_informado;
        int ultimo_julgador;
        int encontrado = 0;

        //recebendo numero de id do processo do usuario
        printf("Questão 2:\n Informe o id do processo: ");
        scanf(" %lld", &id_processo_informado);

        //verificação se o processo informado consta na base de dados
        for (int i = 0; i < num_registros; i++){
            if (id_processo_informado == F[i].id_processo){
                id_processo_informado = F[i].id_processo;
                ultimo_julgador = F[i].id_ultimo_oj;
                encontrado =1;
                break;
            }
        }

        if (encontrado == 1){
            printf("\nProcesso presente no sistema!\n\n");
            printf("ID do processo: %lld |\tID último órgão julgador: %d\n\n", id_processo_informado, ultimo_julgador);
            return ultimo_julgador;

            } else {
            printf("\nProcesso NÃO consta na base de dados!\n\n");
            return ERRO;
        }
    }
//----------------------------------------------------------------------------------------------------------------------
//Questão 3)
    //Determinar o id_processo do processo com dt_recebimento mais antigo;

int ID_ProcessoAntigo(const Processo *F, int num_registros){

    long long id_processo_mais_antigo = 0;
    char data_mais_antiga[11] = "9999-12-31"; // Inicializa com uma data muito futura

    for (int i = 0; i < num_registros; i++) {

        // Verifica se a data de recebimento é válida
        if (strlen(F[i].dt_recebimento) == 10) {

            // Compara as datas como strings
            if (strcmp(F[i].dt_recebimento, data_mais_antiga) < 0) {
                strcpy(data_mais_antiga, F[i].dt_recebimento);
                id_processo_mais_antigo = F[i].id_processo;
            }
        }
    }
    if (id_processo_mais_antigo != 0) {
        printf("Questão 3:\n ID do processo mais antigo: %lld\n\n", id_processo_mais_antigo);
    } else {
        printf("Questão 3:\n Nenhum processo com data de recebimento válida encontrado.\n\n");
    }
    return id_processo_mais_antigo;
}

//----------------------------------------------------------------------------------------------------------------------

//Questões 4 a 9
//Funçoes para contar quantos processos possuem cada flag com valor verdadeiro 
int FlagViolenciaDomestica(const Processo *F, int num_registros){
    int count = 0;
    for (int i = 0; i < num_registros; i++) {
        if (F[i].flag_violencia_domestica == 1) {
            count++;
        }
    }
    return count;
}

int FlagFeminicidio(const Processo *F, int num_registros){
    int count = 0;
    for (int i = 0; i < num_registros; i++) {
        if (F[i].flag_feminicidio == 1) {
            count++;
        }
    }
    return count;
}

int FlagAmbiental(const Processo *F, int num_registros){
    int count = 0;
    for (int i = 0; i < num_registros; i++) {
        if (F[i].flag_ambiental == 1) {
            count++;
        }
    }
    return count;
}

int FlagQuilombolas(const Processo *F, int num_registros){
    int count = 0;
    for (int i = 0; i < num_registros; i++) {
        if (F[i].flag_quilombolas == 1) {
            count++;
        }
    }
    return count;
}

int FlagIndigenas(const Processo *F, int num_registros){
    int count = 0;
    for (int i = 0; i < num_registros; i++) {
        if (F[i].flag_indigenas == 1) {
            count++;
        }
    }
    return count;
}

int FlagInfancia(const Processo *F, int num_registros){
    int count = 0;
    for (int i = 0; i < num_registros; i++) {
        if (F[i].flag_infancia == 1) {
            count++;
        }
    }
    return count;
}

//------------------------------------------------------------------------------------------------------------
//Questão 10
    //Função para calcular a diferença em dias entre duas datas no formato "YYYY-MM-DD".
    int DifData(char *Data1, char *Data2){
        struct tm tm1 = {0}, tm2 = {0};
        int y1, m1, d1,y2, m2, d2;
        
        if (sscanf(Data1, "%d-%d-%d", &y1, &m1, &d1) != 3) {
            printf("Formato de data inválido para Data1: %s\n\n", Data1);
            return ERRO;
        }

        if (sscanf(Data2, "%d-%d-%d", &y2, &m2, &d2) != 3) {
            printf("Formato de data inválido para Data2: %s\n\n", Data2);
            return ERRO;
        }

        tm1.tm_year = y1 - 1900; // Anos desde 1900
        tm1.tm_mon = m1 - 1;     // Meses desde janeiro (0-11)
        tm1.tm_mday = d1;

        tm2.tm_year = y2 - 1900; 
        tm2.tm_mon = m2 - 1;     
        tm2.tm_mday = d2;

        time_t t1 = mktime(&tm1);
        time_t t2 = mktime(&tm2);

        // Verifica se a conversão foi bem sucedida para o modelo time_t
        if (t1 == (time_t)-1 || t2 == (time_t)-1){
            printf("Erro ao converter datas.\n\n");
            return ERRO;
        }

        double diferenca = difftime(t2,t1);
        return (int) (diferenca / (60 * 60 * 24)); // Converte segundos para dias (60 segundos * 60 minutos * 24 horas)
    }

//----------------------------------------------------------------------------------------------------------------------
//Questão 11 
    //Determinar o percentual de cumprimento da meta1
    float CalculoMeta1(const Processo *F, int num_registros){
        
        int cont_julgadom1 = 0;
        int cont_cnm1 = 0;
        int cont_desm1 = 0;
        int cont_susm1 = 0;
        float valor_meta1;
        int denominador;

      //loop para determinação dos contadores
        for(int i=0; i< num_registros; i++){
           if (F[i].julgadom1 != 0) cont_julgadom1++;
           if (F[i].cnm1 != 0) cont_cnm1++;
           if (F[i].desm1 != 0) cont_desm1++;
           if (F[i].susm1 != 0) cont_susm1++;
        }

        printf("%d processos julgados (mérito).\n", cont_julgadom1);
        printf("%d Casos novos de conhecimento.\n", cont_cnm1);
        printf("%d processos desmembrados.\n", cont_desm1);
        printf("%d processos suspensos (paralisados).\n\n", cont_susm1);
        printf("\t------x------\n\n");

    //verificação de divisão por 0
        denominador = cont_cnm1 + cont_desm1 - cont_susm1;
        if (denominador == 0) {
            printf("Erro: divisão por zero na fórmula da meta1!!\n\n");
            return ERRO;
        }

        valor_meta1 = ((float)cont_julgadom1 / denominador) * 100.0;
        printf("Valor meta1 = %.4f%%\n\n", valor_meta1);

        return valor_meta1;
    }

    //----------------------------------------------------------------------------------------------------------
    //Questão 12 - gerar um arquivo CSV com todos os processos julgados (mérito) na Meta 1.
    Processo *ProcessosJulgadosM1 (const Processo *F, int num_registros){
        int cont_julgados = 0;

    //laço para contagem de processos julgados
    for (int i=0; i<num_registros; i++){
          if (F[i].julgadom1 == 1){
            cont_julgados++;
        }
    }

    //verificação se houve algum processo julgado
    if (cont_julgados == 0){
        printf("Questão 12:\n Não houve nenhum processo julgado.\n\n");
        exit(ERRO);
    }

    //alocação de memória para vetor de processo julgados
    Processo *julgados_m1 = malloc((sizeof (Processo)) * cont_julgados);  

    int j=0; //contador do vetor julgados_m1
    //preenchimento do vetor Processo julgados_m1
    for (int i=0; i< num_registros; i++){
            if (F[i].julgadom1 == 1){
                julgados_m1[j] = F[i];
                j++;
            }    
    }

    //impressão de quantidade de processos julgados
    printf("Questão 12:\n Quantidade de processos julgados no merito m1 = %d\n\n", cont_julgados);

    //gerando arquivo csv com todos processos julgados
    FILE *arquivo_julgados_m1 = fopen("Arquivo_julgados_m1.csv", "w");

    //verificação se o arquivo está vazio
    if (arquivo_julgados_m1 == NULL){
        printf("Erro ao abrir arquivo.\n\n");
        exit(ERRO);
    }

    //cabeçalho do arquivo
    fprintf(arquivo_julgados_m1, "id_processo;numero_sigilo;sigla_grau;procedimento;ramo_justica;sigla_tribunal;id_tribunal;recurso;id_ultimo_oj;dt_recebimento;id_ultima_classe;flag_violencia_domestica;flag_feminicidio;flag_ambiental;flag_quilombolas;flag_indigenas;flag_infancia;decisao;dt_resolvido;cnm1;primeirasentm1;baixm1;decm1;mpum1;julgadom1;desm1;susm1\n");

    //laço de impressão
    for (int i=0; i < cont_julgados; i++){
        fprintf(arquivo_julgados_m1, "%lld; %s; %s; %s; %s; %s; %d; %d; %d; %s; %d; %d; %d; %d; %d; %d; %d; %d; %s; %d; %d; %d; %d; %d; %d; %d; %d\n",
        julgados_m1[i].id_processo, julgados_m1[i].numero_sigilo, julgados_m1[i].sigla_grau, julgados_m1[i].procedimento, julgados_m1[i].ramo_justica, julgados_m1[i].sigla_tribunal,
    julgados_m1[i].id_tribunal,julgados_m1[i].recurso, julgados_m1[i].id_ultimo_oj, julgados_m1[i].dt_recebimento, julgados_m1[i].id_ultima_classe, julgados_m1[i].flag_violencia_domestica, julgados_m1[i].flag_feminicidio,
    julgados_m1[i].flag_ambiental, julgados_m1[i].flag_quilombolas, julgados_m1[i].flag_indigenas, julgados_m1[i].flag_infancia, julgados_m1[i].decisao, julgados_m1[i].dt_resolvido,
    julgados_m1[i].cnm1, julgados_m1[i].primeirasentm1, julgados_m1[i].baixm1, julgados_m1[i].decm1, julgados_m1[i].mpum1, julgados_m1[i].julgadom1, julgados_m1[i].desm1,
    julgados_m1[i].susm1);
    
    }

    printf("Arquivo 'Arquivo_julgados_m1.csv' gerado com sucesso!\n\n");
    //fechamento de arquivo
    fclose(arquivo_julgados_m1);
    return julgados_m1;
    
    }


