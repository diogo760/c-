
#include <iostream>
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// CONFIGURACOES
const int LARGURA = 60;
const int ALTURA = 22;
const int TAM_RAQUETE = 4;
const int PONTOS_VITORIA = 5;

HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);

string nome;

int jogadorY, iaY;
int bolaX, bolaY;
int velocidadeX, velocidadeY;

int pontosJogador = 0;
int pontosIA = 0;

int dificuldade = 2;

string nomeDificuldade = "Medio";

vector<string> historico;

// CORES
void cor(int c)
{
    SetConsoleTextAttribute(consola, c);
}

// POSICAO DO CURSOR
void cursor(int x, int y)
{
    COORD pos;
    pos.X = x;
    pos.Y = y;

    SetConsoleCursorPosition(consola, pos);
}

// ESCONDER CURSOR
void esconderCursor()
{
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = false;

    SetConsoleCursorInfo(consola, &info);
}

// CARREGAR HISTORICO
void carregarHistorico()
{
    ifstream ficheiro("partidas.txt");

    string linha;

    while (getline(ficheiro, linha))
    {
        historico.push_back(linha);
    }

    ficheiro.close();
}

// GUARDAR PARTIDA
void guardarPartida()
{
    string resultado;

    if (pontosJogador > pontosIA)
        resultado = "VITORIA DO " + nome ;
    else
        resultado = "VITORIA DA IA";

    string partida =
        nome + to_string(pontosJogador) +
        " - " + to_string(pontosIA) +
        " IA | " + resultado +
        " | Dificuldade: " + nomeDificuldade;

    historico.push_back(partida);

    ofstream ficheiro("partidas.txt", ios::app);

    ficheiro << partida << endl;

    ficheiro.close();
}

// INICIAR BOLA
void iniciarBola()
{
    bolaX = LARGURA / 2;
    bolaY = ALTURA / 2;

    velocidadeX = (rand() % 2 == 0) ? 1 : -1;
    velocidadeY = (rand() % 2 == 0) ? 1 : -1;
}

// DESENHAR JOGO
void desenhar()
{

    cursor(0, 0);

    cor(11);
    cout << "                 P O N G   A R C A D E\n";

    cor(8);
    cout << "------------------------------------------------------------\n";

    cor(12);
    cout << "          IA: " << pontosIA;

    cor(7);
    cout << "             VS             ";

    cor(11);
    cout << nome << " :"<<  pontosJogador << "\n";

    for (int y = 0; y < ALTURA; y++)
    {
        for (int x = 0; x < LARGURA; x++)
        {
            if (y == 0 || y == ALTURA - 1)
            {
                cor(9);
                cout << "-";
            }
            else if (x == 0 || x == LARGURA - 1)
            {
                cor(9);
                cout << "|";
            }
            else if (x == bolaX && y == bolaY)
            {
                cor(14);
                cout << "O";
            }
            else if (x == 2 &&
                     y >= jogadorY &&
                     y < jogadorY + TAM_RAQUETE)
            {
                cor(11);
                cout << "#";
            }
            else if (x == LARGURA - 3 &&
                     y >= iaY &&
                     y < iaY + TAM_RAQUETE)
            {
                cor(12);
                cout << "#";
            }
            else if (x == LARGURA / 2)
            {
                cor(8);
                cout << ".";
            }
            else
            {
                cout << " ";
            }
        }

        cout << "\n";
    }

    cor(8);
    cout << "------------------------------------------------------------\n";

    cor(11);
    cout << " W / S ";

    cor(7);
    cout << " Mover raquete     ";

    cor(14);
    cout << "ESC ";

    cor(7);
    cout << " Sair do jogo";

    cout << "\nDificuldade: " << nomeDificuldade;

    cor(7);
}

// CONTROLAR JOGADOR
void controlarJogador()
{
    while (_kbhit())
    {
        int tecla = _getch();

        if (tecla == 27)
            exit(0);

        if (tecla == 'w' || tecla == 'W')
        {
            if (jogadorY > 1)
                jogadorY--;
        }

        if (tecla == 's' || tecla == 'S')
        {
            if (jogadorY < ALTURA - TAM_RAQUETE - 1)
                jogadorY++;
        }

        if (tecla == 0 || tecla == 224)
        {
            tecla = _getch();

            if (tecla == 72 && jogadorY > 1)
                jogadorY--;

            if (tecla == 80 &&
                jogadorY < ALTURA - TAM_RAQUETE - 1)
                jogadorY++;
        }
    }
}

// INTELIGENCIA ARTIFICIAL
void controlarIA(int contador)
{
    int centroIA = iaY + TAM_RAQUETE / 2;

    int intervalo;

    if (dificuldade == 1)
        intervalo = 4;
    else if (dificuldade == 2)
        intervalo = 2;
    else
        intervalo = 1;

    if (contador % intervalo != 0)
        return;

    if (bolaX > LARGURA / 2)
    {
        if (centroIA < bolaY &&
            iaY < ALTURA - TAM_RAQUETE - 1)
        {
            iaY++;
        }
        else if (centroIA > bolaY && iaY > 1)
        {
            iaY--;
        }
    }
}

// MOVIMENTAR BOLA
void moverBola()
{
    bolaX += velocidadeX;
    bolaY += velocidadeY;

    // PAREDES
    if (bolaY <= 1 || bolaY >= ALTURA - 2)
    {
        velocidadeY *= -1;
    }

    // RAQUETE DO JOGADOR
    if (velocidadeX < 0 &&
        bolaX == 3 &&
        bolaY >= jogadorY &&
        bolaY < jogadorY + TAM_RAQUETE)
    {
        velocidadeX = 1;
    }

    // RAQUETE DA IA
    if (velocidadeX > 0 &&
        bolaX == LARGURA - 4 &&
        bolaY >= iaY &&
        bolaY < iaY + TAM_RAQUETE)
    {
        velocidadeX = -1;
    }

    // PONTO DA IA
    if (bolaX <= 1)
    {
        pontosIA++;
        iniciarBola();
        Sleep(500);
    }

    // PONTO DO JOGADOR
    if (bolaX >= LARGURA - 2)
    {
        pontosJogador++;
        iniciarBola();
        Sleep(500);
    }
}

// INICIAR PARTIDA
void jogar()
{
    pontosJogador = 0;
    pontosIA = 0;

    jogadorY = 9;
    iaY = 9;

    iniciarBola();

    int contador = 0;

    while (pontosJogador < PONTOS_VITORIA &&
           pontosIA < PONTOS_VITORIA)
    {
        controlarJogador();

        controlarIA(contador);

        moverBola();

        desenhar();

        Sleep(90);

        contador++;
    }

    system("cls");

    cor(11);
    cout << "\n\n          ==============================\n";
    cout << "                  FIM DA PARTIDA\n";
    cout << "          ==============================\n\n";

    if (pontosJogador == PONTOS_VITORIA)
    {
        cor(10);
        cout << "               GANHASTE! PARABENS!\n";
    }
    else
    {
        cor(12);
        cout << "                 A IA GANHOU!\n";
    }

    cor(14);
    cout << "\n             RESULTADO FINAL\n\n";

    cor(11);
    cout << "                 JOGADOR: " << pontosJogador << "\n";

    cor(12);
    cout << "                 IA:      " << pontosIA << "\n";

    cor(7);

    guardarPartida();

    cout << "\n\n Pressiona uma tecla para voltar ao menu...";
    _getch();
}

// MENU DE DIFICULDADE
void menuDificuldade()
{
    int opcao;

    do
    {
        system("cls");

        cor(11);
        cout << "\n\n          ===== DIFICULDADE =====\n\n";

        cor(10);
        cout << "          1. FACIL\n";

        cor(14);
        cout << "          2. MEDIO\n";

        cor(12);
        cout << "          3. DIFICIL\n";

        cor(7);
        cout << "\n          0. VOLTAR\n\n";

        cout << "          Escolhe: ";

        cin >> opcao;

        if (opcao == 1)
        {
            dificuldade = 1;
            nomeDificuldade = "Facil";
        }
        else if (opcao == 2)
        {
            dificuldade = 2;
            nomeDificuldade = "Medio";
        }
        else if (opcao == 3)
        {
            dificuldade = 3;
            nomeDificuldade = "Dificil";
        }

    } while (opcao < 0 || opcao > 3);

    cin.ignore(1000, '\n');
}

// HISTORICO
void mostrarHistorico()
{
    system("cls");

    cor(11);
    cout << "\n\n          ===== HISTORICO DE PARTIDAS =====\n\n";

    cor(7);

    if (historico.empty())
    {
        cout << "          Ainda nao existem partidas.\n";
    }
    else
    {
        int inicio = 0;

        if (historico.size() > 10)
            inicio = historico.size() - 10;

        for (int i = (int)historico.size() - 1; i >= inicio; i--)
        {
            cor(14);
            cout << "          " << historico[i] << "\n\n";
            cor(7);
        }
    }

    cout << "\n          Pressiona uma tecla para voltar...";
    _getch();
}

// MENU PRINCIPAL
void menuPrincipal()
{
    int opcao;

    do
    {
        system("cls");

        cor(11);
        cout << "\n\n";
        cout << "          ==============================\n";
        cout << "                  PONG ARCADE\n";
        cout << "          ==============================\n\n";

        cor(10);
        cout << "                  1. JOGAR\n";

        cor(14);
        cout << "                  2. DIFICULDADE\n";

        cor(13);
        cout << "                  3. HISTORICO\n";

        cor(12);
        cout << "                  4. SAIR\n";

        cor(11);
        cout << "\n          ==============================\n";

        cor(7);
        cout << "\n          Dificuldade atual: " << nomeDificuldade;

        cout << "\n\n          Escolhe uma opcao: ";

        cin >> opcao;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            opcao = 0;
        }

        switch (opcao)
        {
            case 1:
                jogar();
                break;

            case 2:
                menuDificuldade();
                break;

            case 3:
                mostrarHistorico();
                break;

            case 4:
                system("cls");
                cor(11);
                cout << "\n\n          Obrigado por jogar PONG ARCADE!\n";
                cor(7);
                break;

            default:
                cor(12);
                cout << "\n          Opcao invalida!";
                Sleep(1000);
        }

    } while (opcao != 4);
}

// PROGRAMA PRINCIPAL
int main()
{
    cout << "qual e o nome que queres usar??";
    cin >> nome;
    srand((unsigned)time(0));

    system("mode con: cols=80 lines=35");

    esconderCursor();

    carregarHistorico();

    menuPrincipal();

    return 0;
}
