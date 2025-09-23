/*COMPONENTES DO GRUPO: 
EDUARDO VENÂNCIO
IDALMO PETRUCCI
LEONA RODRIGUES
JOSÉ JOALISON
VINICIUS LUIZ BRASIL
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h> //Apenas para pontuação

#include "tabela.h"

int main() {
    // Configura o locale para português brasileiro
    setlocale(LC_ALL, "pt_BR.UTF-8");
    
    int num_registros = 0;
    
    printf("==========================x Inicio do processo x===================================\n\n");
    Processo *T = LerDados("TJDFT_filtrado.csv", &num_registros);
    printf("------------------------------|\n\n");
    
    //O número de processos presentes na base de dados
    printf("Questão 1:\n Total de registros lidos: %d\n\n", num_registros);
    printf("------------------------------|\n\n");
    
    //-------------------------------------------------------------------------------------------------------
    //Questão 2
    ID_UltimoJulgador (T, num_registros);
    printf("------------------------------|\n\n");
    
    //---------------------------------------------------------------------------------------------------------
    //Questão 3
    ID_ProcessoAntigo(T, num_registros);
    printf("------------------------------|\n\n");
    
    //---------------------------------------------------------------------------------------------------------
    //Questões 4 a 9 
    printf("Questão 4:\n Flag violencia domestica: %d\n\n", FlagViolenciaDomestica(T, num_registros));
    printf("------------------------------|\n\n");
    
    printf("Questão 5:\n Flag feminicidio: %d\n\n", FlagFeminicidio(T, num_registros));
    printf("------------------------------|\n\n");
    
    printf("Questão 6:\n Flag ambiental: %d\n\n", FlagAmbiental(T, num_registros));
    printf("------------------------------|\n\n");

    printf("Questão 7:\n Flag quilombolas: %d\n\n", FlagQuilombolas(T, num_registros));
    printf("------------------------------|\n\n");

    printf("Questão 8:\n Flag indigenas: %d\n\n", FlagIndigenas(T, num_registros));
    printf("------------------------------|\n\n");

    printf("Questão 9:\n Flag infancia: %d\n\n", FlagInfancia(T, num_registros));
    printf("------------------------------|\n\n");

    //---------------------------------------------------------------------------------------------------------
    //Questão 10
    
    int DifDatas = DifData(T[0].dt_recebimento,T[0].dt_resolvido);
    printf("Questão 10:\n Diferença entre as datas do processo %lld é de %d dias\n\n", T[0].id_processo, DifDatas);
    printf("------------------------------|\n\n");

    //-------------------------------------------------------------------------------------------------------
    //Questão 11    
    printf("Questão 11:\n Calculando a Meta 1...\n");
    CalculoMeta1(T, num_registros);
    printf("------------------------------|\n\n");

    //----------------------------------------------------------------------------------------------------------
    //Questão 12 
    
    ProcessosJulgadosM1(T, num_registros);
    printf("============================x Fim do processo x===================================\n\n");
    
    //liberação de memória
    free(T);
    return 0;
}