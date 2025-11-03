#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int bombas = 10;
char campo[9][9];//matriz que o usario ver
char backcampo[9][9];//matriz que o usuario nao ver
int cont;
void imprimir_jogo(){

    printf("\t");
    for(int i = 0; i < 9; i++)
        printf("   %d", i);
    printf("\n");
    for(int i = 0; i<9; i++){
        printf("\t%d ",i);
        for (int j = 0; j<9; j++){
            if(j<8)
                printf(" %c |", campo[i][j]);
            else
                printf(" %c ", campo[i][j]);
        }
        if(i<8)
            printf("\n\t  -----------------------------------\n");
        else
            printf("\n\n");
    }
}
void preencher_com_espaco(){
    for(int i = 0; i<9; i++){
        for (int j = 0; j<9; j++){
            campo[i][j] = ' ';
        }
    }
}
void somatorio(int x, int y){
    if(x>=0 && x <= 8 && y>=0 && y<=8){
        if (backcampo[x][y] == '*'){
                cont++;
        }
    }
}

void preencher_backcampo(){
    //vamos preencher o nosso jogo de forma aleatoria, como base, utilizei o fato do nosso jogo ter 15 bombas.
    int linha, coluna, i = 0;
    srand(time(NULL));
    while(i < bombas){
        linha = rand() % 9;
        coluna = rand() %9;
        if (backcampo[linha][coluna] != '*'){
            backcampo[linha][coluna] = '*';
            i++;
        }
    }
    //somatorio bombas ao redor
    for(i = 0; i<9; i++){
        for(int j = 0; j<9; j++){
            if (backcampo[i][j] != '*'){
                cont = 0;
                somatorio(i-1,j);
                somatorio(i-1,j-1);
                somatorio(i-1,j+1);
                somatorio(i,j-1);
                somatorio(i,j+1);
                somatorio(i+1,j);
                somatorio(i+1,j-1);
                somatorio(i+1,j+1);
                backcampo[i][j] = cont + '0';
            }
        }
     }
}
void abrir_celula(int x, int y){
    if(x>=0 && x <= 8 && y>=0 && y<=8){
        if (backcampo[x][y] == '0' && campo[x][y] == ' '){
            campo[x][y] = backcampo[x][y];
            abrir_celula(x-1,y);
            abrir_celula(x-1,y-1);
            abrir_celula(x-1,y+1);
            abrir_celula(x,y-1);
            abrir_celula(x,y+1);
            abrir_celula(x+1,y);
            abrir_celula(x+1,y-1);
            abrir_celula(x+1,y+1);
        }
        campo[x][y] = backcampo[x][y];
    }
}
void imprimir_jogo_final(char caracter){
    for(int i = 0; i<9; i++){
        for(int j = 0; j<9; j++){
            if (backcampo[i][j] == '*'){
                campo[i][j] = caracter;
            }
        }
    }
    imprimir_jogo();
}
int verifica_fim_de_jogo(int x, int y){
    cont = 0;
    if (campo[x][y] == '*'){
        imprimir_jogo_final('*');
        printf("\nA casa escolhida contia uma bomba\nVoce perdeu...\n\n");
        return 0;
    }
    else{
        for(int i = 0; i<9; i++){
            for(int j = 0; j<9; j++){
                if(campo[i][j] == ' ' || backcampo[i][j] == '*')
                    cont++;
            }
        }
        if (cont == bombas){
            printf("Voce conseguiu abrir todas as casas sem encontrar bombas\nVoce venceu, muito bem :)\n\n");
            return 0;
        }
    }
}

int main()
{   int opc;
    do{
        int x,y, venceu;
        preencher_com_espaco();
        preencher_backcampo();
        printf("\n\t\t    CAMPO MINADO\n\n");
        imprimir_jogo();
         //ler jogadas
         do{
             do{
                printf("Escolha a posicao que voce deseja jogar: ");
                scanf("%d%d", &x,&y);
                if(x > 8 || x < 0 || y < 0 || y > 8)
                    printf("Jogada Invalida, essa posicao nao existe...\n\n");
             }while(x > 8 || x < 0 || y < 0 || y > 8);

            abrir_celula(x,y);
            venceu = verifica_fim_de_jogo(x,y);
            if (venceu != 0){
                printf("\n");
                imprimir_jogo();
            }
         }while(venceu);
         printf("Para jogar novamente digite 1: ");
         scanf("%d", &opc);
    }while(opc == 1);

    return 0;
}
