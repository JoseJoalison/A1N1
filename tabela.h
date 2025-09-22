#ifndef TABELA_H
#define TABELA_H

#define ERRO -1

// Estrutura que representa um registro do arquivo CSV
typedef struct {
    long long id_processo;
    char numero_sigilo[100];
    char sigla_grau[10];
    char procedimento[100];
    char ramo_justica[50];
    char sigla_tribunal[20];
    int id_tribunal;
    int recurso;
    int id_ultimo_oj;
    char dt_recebimento[20];
    int id_ultima_classe;
    int flag_violencia_domestica;
    int flag_feminicidio;
    int flag_ambiental;
    int flag_quilombolas;
    int flag_indigenas;
    int flag_infancia;
    int decisao;
    char dt_resolvido[50];
    int cnm1;
    int primeirasentm1;
    int baixm1;
    int decm1;
    int mpum1;
    int julgadom1;
    int desm1;
    int susm1;
} Processo;

    //Protótipo da função para ler os dados do arquivo CSV
    Processo *LerDados(char *NomeArquivo, int *num_registros);

    //Questão 2
    //Protótipo de função para determinar o id do último órgão julgador a partir do id do processo
    int id_ultimo_julgador (const Processo *F, int num_registros);
    
    //Questão 3
    //Protótipo da função para determinar o id do processo mais antigo 
    int idProcessoAntigo(const Processo *F, int num_registros);
    
    //Questão 4
    //Protótipo da função para contar quantos processos possuem a flag de violência doméstica
    int FlagViolenciaDomestica(const Processo *F, int num_registros);

    //Questão 5
    //Protótipo da função para contar quantos processos possuem a flag de feminicídio
    int FlagFeminicidio(const Processo *F, int num_registros);
    
    //Questão 6
    //Protótipo da função para contar quantos processos possuem a flag ambiental
    int FlagAmbiental(const Processo *F, int num_registros);
    
    //Questão 7
    //Protótipo da função para contar quantos processos possuem a flag de quilombolas
    int FlagQuilombolas(const Processo *F, int num_registros);

    //Questão 8
    //Protótipo da função para contar quantos processos possuem a flag de indígenas
    int FlagIndigenas(const Processo *F, int num_registros);
    
    //Questão 9
    //Protótipo da função para contar quantos processos possuem a flag de infância
    int FlagInfancia(const Processo *F, int num_registros);

    //Questão 10
    //Protótipo da função para calcular a diferença entre duas datas
    int DifData(char *Data1, char *Data2);
    
    //Questão 11
    //Protótipo da função de cálculo do índice de metas de processos julgados Meta1
    float calculoMeta1(const Processo *F, int num_registros);

    //Questão 12
    //Protótipo da função para gerar um vetor com todos os processos julgados no mérito da Meta 1 (julgadom1)
    Processo *processos_julgados_m1 (const Processo *F, int num_registros);

#endif