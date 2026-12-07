# Projeto-IPPD---2026
## Solução em programação paralela do problema: The Knight's Tour Problem

### Descrição do Problema
O problema abordado é baseado no movimento da peça do cavalo em um tabuleiro de xadrez.
O cavalo se move "em forma de L", ou seja, representando o tabuleiro como uma matriz quadrada ixi,
a peça avança uma posição em um eixo e duas posições no outro, assim havendo até oito posições possíveis
a cada movimento.  
O chamado _tour_ do cavalo corresponde à sequência de movimentos para que ele pare em todas as casas
do tabuleiro uma única vez. O objetivo é desenvolver uma programa que busca o _tour_ de um cavalo em
uma posição inicial axb em um tabuleiro de dimensão i.  
### Análise do Código
A solução sequencial do problema está disponível em: 
https://github.com/hpc-fci-mackenzie/mpp/blob/master/13/problemset.pdf  
Sobre o código fornecido foi feita uma ánalise e elaboração de comentários com auxílio da ferramenta ChatGPT conforme
o prompt: "Revise e analise o código passo a passo".  
É declarada uma matriz com as oito possíveis combinações de movimentos do cavalo para testá-las dentro de um laço.
```
const int moves[8][2]={1,2, 2,1, 2,-1, 1,-2, -1,-2, -2,-1, -2,1, -1,2};
```
O tabuleiro de xadrez também é uma matriz de dimensão determinada pela variável _size_.
```
vector< vector< int > > board;
  int sx, sy, size;
```
As casas são definidas com valor -1 representando que ainda não foram visitadas pelo cavalo.
```
board.resize(size);
  for(int i = 0; i < size; ++i)
    board[i].resize(size);
    
for(int i = 0; i < size; ++i)
  for(int j = 0; j < size; ++j)
    board[i][j] = -1;
```
O tabuleiro é copiado para que passos sejam testados sem alterar valores antes de serem validados.
```
for(int i = 0; i < size; ++i)
  for(int j = 0; j < size; ++j)
    board[i][j] = T.board[i][j];
```
A busca da solução é feita por uma função recursiva que testa movimentos possíveis até encontrar um válido e 
à partir dele explora novos movimentos até um encontrar o _tour_ do cavalo.
```
bool tour::findtour(tour& T, int imove) {
  //Retorna true quando todas as casas do tabuleiro foram visitadas
  if(imove == (size*size - 1)) {
    cout << T << endl;
    return true;
  }

  // make a move
  //Posicao atual
  int cx = T.sx;
  int cy = T.sy;
  int cs = T.size;
  
  //Testa os oito movimentos possiveis
  for (int i = 0; i < 8; ++i) {
    int tcx = cx + moves[i][0];
    int tcy = cy + moves[i][1];
    if (
        // Is this a valid move?
        //O movimento eh valido?
        (tcx >= 0) && (tcy >= 0) && (tcx < cs) && (tcy < cs) &&
        //O movimento eh inedito?
        (T.board[tcx][tcy] == -1)
        ) {
      //Copia o tabuleiro
      tour temp(T);
      //Atribui numero do movimento para a casa visitada
      temp.board[tcx][tcy] = imove+1;
      //Atualiza coordenadas do cavalo
      temp.sx = tcx;
      temp.sy = tcy;
      //Passo recursivo
      if(findtour(temp, imove+1)) {
        return true;
      }
    }
  }
  return false;
}
```
O programa recebe como entradas a dimensão i do tabuleiro (>= 5) e a posição inicial do cavalo (0 <= x,y < i).
```
int main() {
    int size, startx, starty;

    cin >> size;
    cin >> startx;
    cin >> starty;
    
    auto start = chrono::steady_clock::now();

    tour t(size, startx, starty);
    
    auto stop = chrono::steady_clock::now();
    
    double tempo = chrono::duration<double, milli>(stop - start).count();
    cout << "Tempo total gasto = " << tempo << " ms" << endl;
    return 0;
}
```
### Custo Computacional e Estratégia de Paralelização
O custo está principalmente relacionado com a recursividade do código e testes de múltiplas possibilidades a cada movimento.
Por isso foi decidido o uso de OpenMP e suas diretivas para paralelização de tarefas.
As principais alterações

### Ambiente de Testes
CPU: 
Memória: 16 GB
Compilador: 
