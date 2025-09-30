#include <stdio.h>

/*Nesse código coloquei tudo que aprendi até agora na programação em c, como:
Loops Aninhados
Arrays
Recursivas 
E outras funcionalidades básicas da programação 
Fizemos como trabalho de encerramento de matéria essa atividade de Batalha Naval 
Onde contém um tabuleiro de matriz 10x10 e habilidades para tentar afundar navios em formas geométricas:
Octaedro, cone e cruz. Que são exibidas no tabuleiro do jogo. */


void mostrarTabuleiro (int tabuleiro [10][10]){
    for (int linha = 0; linha < 10; linha++){
        for(int coluna = 0; coluna <10; coluna++){
            printf("%d ",tabuleiro [linha][coluna]);
        }
        printf("\n");
    }
}


void construirCone (int cone [3][5]){
    for (int linha = 0; linha < 3; linha++){
        for (int coluna = 0; coluna < 5; coluna++){
            int centro = 5/2; //centro da habilidade, nele estou me baseando para começar a habilidade
        
            /*funciona da seguinte forma: o cone, por exemplo, de matrix 3x5, começa na linha 0 e coluna 0 e vai até a 4 das colunas
            no centro dessa matriz se encontra a coluna 2 e linha 1. e por ali eu conduzo o codigo sobre o tamanho das habilidades*/
            
            if (coluna >= centro - linha && coluna <= centro + linha) {
                
                /*A coluna atual é maior ou igual a (centro - linha)
                  A coluna atual é menor ou igual a (centro + linha)
                  E as duas frases precisam ser verdadeiras para o código continuar*/
                
                cone [linha][coluna] = 1; 
            } else {
               
                cone [linha][coluna] = 0;
            
            }/*onde a condição for verdadeira se coloca 1, falsa deixa o 0*/
        }
    }
}

void construirCruz (int cruz [5][5]){
    for (int linha =0; linha < 5; linha++){
        for (int coluna = 0; coluna < 5; coluna++){
            int centro = 5/2;
            if (linha == centro || coluna == centro){ 
                
                /*as duas barras siginficam OU, e a condição se da por 
                verdadeira quando a linha e coluna estao no centro (2) 
                entao se forma o 1 pra cima e 1 para os lados no centro da imagem formada */ 
                
                cruz [linha][coluna] = 1;
            }else{
                cruz [linha][coluna] = 0;
            }
        }
    }
}

void construirOctaedro (int octaedro [5][5]){
    int centro = 5/2; 

    for (int linha = 0; linha < 5; linha++){
        for (int coluna = 0; coluna < 5; coluna++){

            /*Aqui calculamos quantos passos a linha ou coluna está distante do centro
            e como nao pode ser negativo, tem que transformar em positivo*/

            int distanciaLinha = linha - centro;
            if (distanciaLinha < 0){
                distanciaLinha = - distanciaLinha;
            }
            int distanciaColuna = coluna - centro;
            if (distanciaColuna < 0){
                distanciaColuna = -distanciaColuna;
            }
            // condição de formação do octaedro
            if (distanciaLinha + distanciaColuna <= centro){
                octaedro [linha][coluna] = 1 ;
            }else {
                octaedro [linha][coluna] = 0 ;
            }

        }
    }
}


void aplicarHabilidade (int tabuleiro [10][10], int *habilidade, int linhasHabilidade, int colunasHabilidade, int origemLinha, int origemColuna){
    int centroLinha = linhasHabilidade/2; //centro vertical da habilidade
    int centroColuna = colunasHabilidade/2; //centro horizontal da habilidade

    for (int linha = 0; linha < linhasHabilidade; linha++){
        for (int coluna = 0; coluna < colunasHabilidade; coluna++){

            //aqui vamos pra condição da habilidade
            int valor = habilidade[linha * colunasHabilidade + coluna];
            if (valor == 1){ // se faz parte da habilidade
                int posicaoLinha = origemLinha + (linha - centroLinha); //mede o quanto esta afastado do centro da habilidade (baixo/cima)
                int posicaoColuna = origemColuna + (coluna - centroColuna); //mede o quanto esta afastado do centro da habilidade (esquerda/direita)
                
                /*Essa origem é de fato a origem onde eu vou iniciar a habilidade, entao se faz a equação para preencher os condicionais*/
                
                if (posicaoLinha >= 0 && posicaoLinha < 10 && posicaoColuna >= 0 && posicaoColuna < 10){
                    if (tabuleiro [posicaoLinha][posicaoColuna] == 0){/*Essa condição é pra marcar somente se for 0 no tabuleiro
                        evitando que sobrescreva os navios ou demais marcações. Portuguesando: A posiçaõ da linha e da coluna dentro do 
                        tabuleiro tem que ser 0 para poder marcar o 5 logo abaixo*/
                        tabuleiro [posicaoLinha][posicaoColuna] = 5;
                    }
                }
            }
        }
    }
}

int main (){
    //Vamos criar o tabuleiro no terminal
    int tabuleiro [10][10];
    for (int linha = 0; linha < 10; linha++) {
        for (int coluna = 0; coluna < 10; coluna++) {
            tabuleiro[linha][coluna] = 0; //Portuguesando: AS linhas e colunas no tabuleiro serao "Chamados" de 0;
        }
    }

    //Criando as Habilidades no tabuleiro
    int cone [3][5];  
    int cruz [5][5];
    int octaedro [5][5];

    /*Puxando do Void as variaveis que criamos e as suas condicionais para existirem
    abaixo jogaremos no terminal com sua matriz e condicionais*/

    construirCone (cone);
    construirCruz (cruz);
    construirOctaedro(octaedro);

    //colocando as habilidades no tabuleiro
    aplicarHabilidade(tabuleiro, &cone[0][0], 3, 5, 2, 2);     // cone 3x5 — centro em (2,2)
    aplicarHabilidade(tabuleiro, &cruz[0][0], 5, 5, 2, 7);     // cruz 5x5 — centro em (2,7)
    aplicarHabilidade(tabuleiro, &octaedro[0][0], 5, 5, 7, 2); // octaedro 5x5 — centro em (7,2)

    //agora so colocar o tabuleiro no terminal 
    mostrarTabuleiro (tabuleiro);

    return 0;
}
