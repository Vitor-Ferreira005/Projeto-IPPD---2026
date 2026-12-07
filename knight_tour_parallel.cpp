#include <iostream>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <chrono>
#include <omp.h>
#include <atomic>

using namespace std;

//Flag para marcar quando uma solucao é encontrada
atomic<bool> flag_solucao(false);

//Define a profundidade maxima da arvore de recursao em que sao criadas tasks
int task_limite = 3;

//Possiveis movimentos do cavalo, incrementos e/ou decrementos da posicao atual
const int moves[8][2]={1,2, 2,1, 2,-1, 1,-2, -1,-2, -2,-1, -2,1, -1,2};

class tour {
  //Declara o tabuleiro como um vetor de vetores
  vector< vector< int > > board;
  int sx, sy, size;

public:
  //Funcao que busca uma solucao, recebe o tabuleiro em um dado movimento
  bool findtour(tour& , int );

  // Constructor
  //Por padrao o tabuleiro tem dimensao 5 e o cavalo inicia na posicao 0x0
  tour(int s = 5, int startx = 0, int starty = 0)
    :sx(startx), sy(starty), size(s)
  {
    //Prepara o tabuleiro para a devida dimensao
    board.resize(size);
    for(int i = 0; i < size; ++i)
      board[i].resize(size);
    
    //Cada posicao tem valor -1 quando ainda não foi visitada pelo cavalo
    for(int i = 0; i < size; ++i)
      for(int j = 0; j < size; ++j)
        board[i][j] = -1;
        
    //Inicia posicao inicial do cavalo com valor 0
    //Cada posicao tem valor igual o numero de seu movimento depois de ser visitada pelo cavalo
    board[sx][sy] = 0;
    //Inicio da solucao
    if(!findtour(*this, 0))
      cout << "No solutions found\n";
  }
  
  /*
  Prepara para copiar o tabuleiro,
  isso serve para que movimentos possiveis 
  sejam explorados antes de alterar o estado do tabuleiro
  */
  //Copia constructor
  tour(const tour& T): sx(T.sx), sy(T.sy), size(T.size) 
  {
    this->board.resize(size);
    for(int i = 0; i < size; ++i)
      board[i].resize(size);
    
  //Copia o tabuleiro
  for(int i = 0; i < size; ++i)
    for(int j = 0; j < size; ++j)
      board[i][j] = T.board[i][j];
  }

  //Funcao para imprimir o tabuleiro na tela ao fim da execucao
  friend std::ostream& operator<<
  (std::ostream& os, const tour& T);
};

std::ostream& operator<<(std::ostream& os, const tour& T) {
  int size = T.size;
  
  for(int i = 0; i < size; ++i) {
    for(int j = 0; j < size; ++j)
      os << setw(2) << T.board[i][j] << " ";
    os << endl;
  }
  return os;
}

//Funcao recursiva que busca a solucao, recebe estado do tabuleiro e ultimo movimento feito

bool tour::findtour(tour& T, int imove) {

  // Verifica se outra thread ja encontrou a solucao
  if (flag_solucao.load())
      return false;

  // Retorna true quando todas as casas foram visitadas
  if (imove == (size * size - 1)) {

      bool aux = false;

      // Apenas uma thread imprime a solucao
      if (flag_solucao.compare_exchange_strong(aux, true)) {
          cout << T << endl;
      }

      return true;
  }

  int cx = T.sx;
  int cy = T.sy;
  int cs = T.size;

  // Testa os oito movimentos possiveis
  for (int i = 0; i < 8; ++i) {
    //Se outra thread achar a solucao durante, interrompe o laco
    if (flag_solucao.load())
      break;

    int tcx = cx + moves[i][0];
    int tcy = cy + moves[i][1];

    if (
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
      
      //Paraleliza parte dos movimentos
      if (imove < task_limite) {
        //Variaveis privadas evitam sobreescritas da solucao
        #pragma omp task firstprivate(temp, imove)
          {
            findtour(temp, imove + 1);
          }

        } else {
                // Continua a busca sequencialmente
                findtour(temp, imove + 1);
          }
  }
}

    // Aguarda as tarefas criadas
    if (imove < task_limite) {
        #pragma omp taskwait
    }

    return flag_solucao.load();
}

int main() {
    int size, startx, starty;

    cin >> size;
    cin >> startx;
    cin >> starty;
    
    auto start = chrono::steady_clock::now();

    #pragma omp parallel
    {
      #pragma omp single
        tour t(size, startx, starty);
    }
    
    auto stop = chrono::steady_clock::now();
    
    double tempo = chrono::duration<double, milli>(stop - start).count();
    cout << "Tempo total gasto = " << tempo << " ms" << endl;
    return 0;
}

