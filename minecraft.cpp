#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand(time(0));

    int mapaMundo[16][16];
    int itensColetados[5] = {0, 0, 0, 0, 0};
    int energiaAtual = 50;
    int posicaoX = 0;
    int posicaoY = 0;
    int objetivoEscolhido = 0;
    bool jogoAtivo = true;
    bool jogadorVenceu = false;

    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 16; j++) {
            int probabilidade = rand() % 100;
            if (probabilidade < 35) {
                mapaMundo[i][j] = 0;
            } else if (probabilidade < 50) {
                mapaMundo[i][j] = 1;
            } else if (probabilidade < 65) {
                mapaMundo[i][j] = 2;
            } else if (probabilidade < 80) {
                mapaMundo[i][j] = 3;
            } else if (probabilidade < 90) {
                mapaMundo[i][j] = 4;
            } else {
                mapaMundo[i][j] = 5;
            }
        }
    }

    mapaMundo[0][0] = 0;

    cout << "Escolha seu objetivo na partida:\n";
    cout << "1 - Luz e calor (4 gravetos, 2 pedras)\n";
    cout << "2 - Comida (1 fruta, 3 animais)\n";
    cout << "3 - Construcao (8 pedras, 4 arvores)\n";
    cout << "Opcao: ";
    cin >> objetivoEscolhido;

    while (jogoAtivo) {
        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 16; j++) {
                if (i == posicaoX && j == posicaoY) {
                    cout << "X ";
                } else {
                    if (mapaMundo[i][j] == 0) {
                        cout << ". ";
                    } else if (mapaMundo[i][j] == 1) {
                        cout << "G ";
                    } else if (mapaMundo[i][j] == 2) {
                        cout << "P ";
                    } else if (mapaMundo[i][j] == 3) {
                        cout << "A ";
                    } else if (mapaMundo[i][j] == 4) {
                        cout << "F ";
                    } else if (mapaMundo[i][j] == 5) {
                        cout << "M ";
                    }
                }
            }
            cout << endl;
        }

        cout << "\nSeu Inventario:\n";
        cout << "Gravetos: " << itensColetados[0] << "\n";
        cout << "Pedras: " << itensColetados[1] << "\n";
        cout << "Arvores: " << itensColetados[2] << "\n";
        cout << "Frutas: " << itensColetados[3] << "\n";
        cout << "Animais: " << itensColetados[4] << "\n";
        cout << "Energia: " << energiaAtual << "\n\n";

        if (objetivoEscolhido == 1 && itensColetados[0] >= 4 && itensColetados[1] >= 2) {
            jogadorVenceu = true;
            jogoAtivo = false;
            break;
        } else if (objetivoEscolhido == 2 && itensColetados[3] >= 1 && itensColetados[4] >= 3) {
            jogadorVenceu = true;
            jogoAtivo = false;
            break;
        } else if (objetivoEscolhido == 3 && itensColetados[1] >= 8 && itensColetados[2] >= 4) {
            jogadorVenceu = true;
            jogoAtivo = false;
            break;
        }

        if (energiaAtual <= 0) {
            jogoAtivo = false;
            break;
        }

        char direcao;
        cout << "Caminhar (w = cima, s = baixo, a = esquerda, d = direita): ";
        cin >> direcao;

        int proximaAcaoX = posicaoX;
        int proximaAcaoY = posicaoY;

        if (direcao == 'w') {
            proximaAcaoX--;
        } else if (direcao == 's') {
            proximaAcaoX++;
        } else if (direcao == 'a') {
            proximaAcaoY--;
        } else if (direcao == 'd') {
            proximaAcaoY++;
        } else {
            cout << "Comando invalido!\n";
        }

        if (proximaAcaoX >= 0 && proximaAcaoX < 16 && proximaAcaoY >= 0 && proximaAcaoY < 16) {
            posicaoX = proximaAcaoX;
            posicaoY = proximaAcaoY;
            energiaAtual--;

            if (mapaMundo[posicaoX][posicaoY] != 0) {
                int tipoItem = mapaMundo[posicaoX][posicaoY];
                
                cout << "Voce achou ";
                switch (tipoItem) {
                    case 1: cout << "um Graveto!\n"; break;
                    case 2: cout << "uma Pedra!\n"; break;
                    case 3: cout << "uma Arvore!\n"; break;
                    case 4: cout << "uma Fruta!\n"; break;
                    case 5: cout << "um Animal!\n"; break;
                }

                cout << "Coletar item? (1 - Sim / 2 - Nao): ";
                int decisaoColeta;
                cin >> decisaoColeta;

                if (decisaoColeta == 1) {
                    if (tipoItem == 1) {
                        itensColetados[0]++;
                    } else if (tipoItem == 2) {
                        itensColetados[1]++;
                    } else if (tipoItem == 3) {
                        itensColetados[2]++;
                    } else if (tipoItem == 4) {
                        itensColetados[3]++;
                        energiaAtual = energiaAtual + 5;
                    } else if (tipoItem == 5) {
                        itensColetados[4]++;
                    }
                    mapaMundo[posicaoX][posicaoY] = 0;
                }
            }
        } else {
            cout << "Limite do cenario atingido!\n";
        }
    }

    if (jogadorVenceu) {
        cout << "Parabens! Missao cumprida!\n";
    } else {
        cout << "O jogo terminou! Voce ficou sem energia.\n";
    }

    return 0;
}