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
As principais alterações no código foi o uso de uma _flag_ global para que todas as threads possam ser interrompidas quando a solução for encontrada; também, as variáveis relacionadas ao estado atual do tabuleiro
tem escopo privado para cada _task_ para evitar sobreescrita incorreta dos dados.
```
atomic<bool> flag_solucao(false);
...
...
...
#pragma omp task firstprivate(temp, imove)
          {
            findtour(temp, imove + 1);
          }
```
### Resultados e Limitações
Ao implementar a paralelização de tarefas, o principal problema encontrado está no teste das possibilidades de movimento do cavalo: a cada iteração, é necessário explorar até oito diferentes movimentos,
cada um deles pode levar à uma nova chamada recursiva. Portanto o número de _tasks_ criadas requer um controle para não sobrecarregar as threads, isso foi feito limitando a diretiva "#pragma omp task" para um número n de movimentos do cavalo. Levando em conta a representação da função recursiva como uma árvore, o código desenvolvido permite a criação de _tasks_ até uma profundidade n.
```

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
```
### Testes da Versão Sequencial (tempo em ms)
|Dimensão do Tabuleiro|Execução 1|Execução 2|Execução 3|Execução 4|Execução 5|Média|Desvio Padrão|
|---|---|---|---|---|---|---|---|
|5|11.0057|10.7802|11.0774|11.0402|10.7106|10.92|0.15|
|6|362.416|359.042|362.924|359.104|361.916|361.31|1.83|
|7|12167.8|12201.4|12177.6|12119.4|12169.6|12640.36|237.26|
|8|16223.6|16257.5|16214.8|16199.3|16479.5|16406.94|215.70|

### Testes da Versão Paralela
#### Para _task_limite_ = 3 e dimensão do tabuleiro = 8
|Nº de Threads|Execução 1|Execução 2|Execução 3|Execução 4|Execução 5|Média|Desvio Padrão|Speedup|Eficiência|
|---|---|---|---|---|---|---|---|---|---|
|2|766.902|764.180|757.423|763.065|760.296|762.3732|3.2580|21.5|10.75|
|4|764.003|233.698|766.792|767.368|236.793|553.7308|260.0465|29.63|7.41|
|8|266.996|776.957|238.885|239.017|238.097|351.9904|212.7666|46.61|5.83|
|16|378.256|379.316|383.702|376.545|375.682|378.7002|2.8053|43.32|2.71|  

### Gráficos: Speedup X Threads & Eficiência X Threads
![Gráfico](graph.PNG)  
![Gráfico](graph(1).PNG)  

### Ambiente de Testes
CPU: Intel® Core™ i7-10700 × 16 
Memória: 16 GB  
Compilador: g++ 13.3.0  
S.O.: ZorinOS 18.1 (Ubuntu 24.04 LTS)  
