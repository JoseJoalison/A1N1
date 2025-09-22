#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h> //Apenas para pontuação

#include "tabela.h"

int main() {
    // Configura o locale para português brasileiro
    setlocale(LC_ALL, "pt_BR.UTF-8");
    
    int num_registros = 0;
    
    printf("==============\n");
    Processo *T = LerDados("amostra.csv", &num_registros);
    
    //Questão 1
    printf("Total de registros lidos: %d\n\n", num_registros);
    printf("==============\n");
    
    //-------------------------------------------------------------------------------------------------------
    //Questão 2
    id_ultimo_julgador (T, num_registros);
    printf("==============\n");
    
    //---------------------------------------------------------------------------------------------------------
    //Questão 3
    idProcessoAntigo(T, num_registros);
    printf("==============\n");
    
    //---------------------------------------------------------------------------------------------------------
    //Questões 4 a 9 
    printf("Flag violencia domestica: %d\n\n", FlagViolenciaDomestica(T, num_registros));
    printf("==============\n");
    
    printf("Flag feminicidio: %d\n\n", FlagFeminicidio(T, num_registros));
    printf("==============\n");
    
    printf("Flag ambiental: %d\n\n", FlagAmbiental(T, num_registros));
    printf("==============\n");
    
    printf("Flag quilombolas: %d\n\n", FlagQuilombolas(T, num_registros));
    printf("==============\n");
    
    printf("Flag indigenas: %d\n\n", FlagIndigenas(T, num_registros));
    printf("==============\n");
    
    printf("Flag infancia: %d\n\n", FlagInfancia(T, num_registros));
    printf("==============\n");
    
    //---------------------------------------------------------------------------------------------------------
    //Questão 10
    
    int DifDatas = DifData(T[0].dt_recebimento,T[0].dt_resolvido);
    printf("Diferença entre as datas do processo %lld é de %d dias\n\n", T[0].id_processo, DifDatas);
    printf("==============\n");
    
//-------------------------------------------------------------------------------------------------------
    //Questão 11    
    calculoMeta1(T, num_registros);
    printf("==============\n");
    
    
//----------------------------------------------------------------------------------------------------------
    //Questão 12 
    
    processos_julgados_m1(T, num_registros);
    
    //liberação de memória
    free(T);
    return 0;
}