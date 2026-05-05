// Jogo do Termo com Perfis - Versao Corrigida
#include <iostream>
#include <fstream>
#include <windows.h>
#include <mmsystem.h>
#include <string>
#include <ctime>
#include <vector>
using namespace std;

#pragma comment(lib, "winmm.lib")

string nomeJogador;
string ficheiroPerfil;

// Funcoes de musica
void tocarMusica(const string& musica) {
    PlaySound(musica.c_str(), NULL, SND_FILENAME | SND_ASYNC);
}

void pararMusica() {
    PlaySound(NULL, 0, 0);
}

// Perfil
void CriarPerfil() {
    cout << "\n[CRIAR PERFIL]\nNome do jogador: ";
    cin >> nomeJogador;
    ficheiroPerfil = nomeJogador + ".txt";

    ofstream perfil(ficheiroPerfil);
    perfil << "Jogador: " << nomeJogador << endl;
    perfil << "Jogos: 0\nVitorias: 0\nNivelMax: 1" << endl;
    perfil.close();

    cout << "Perfil criado com sucesso!\n";
    system("pause");
}

bool CarregarPerfil() {
    cout << "\n[CARREGAR PERFIL]\nNome do jogador: ";
    cin >> nomeJogador;
    ficheiroPerfil = nomeJogador + ".txt";

    ifstream perfil(ficheiroPerfil);
    if (!perfil.is_open()) {
        cout << "Perfil nao encontrado.\n";
        return false;
    }

    string linha;
    cout << "\n--- Dados do Perfil ---\n";
    while (getline(perfil, linha)) {
        cout << linha << endl;
    }
    perfil.close();
    system("pause");
    return true;
}

// Regras
void MostrarRegras() {
    system("cls");
    cout << "\n=== REGRAS DO TERMO ===\n";
    cout << "Tenta adivinhar palavras de 5 letras.\n";
    cout << "Verde: letra certa no lugar certo\n";
    cout << "Amarelo: letra certa no lugar errado\n";
    cout << "Vermelho: letra errada\n";
    system("pause");
}

// Menu
int MenuPrincipal() {
    int opcao;
    system("cls");
    cout << "\n=== MENU ===\n";
    cout << "1. Jogar\n";
    cout << "2. Regras\n";
    cout << "3. Sair\n";
    cout << "Opcao: ";
    cin >> opcao;
    return opcao;
}

int EscolherNivel() {
    int nivel;
    do {
        cout << "\nEscolhe o nivel (1 - Facil, 2 - Medio, 3 - Dificil): ";
        cin >> nivel;
    } while (nivel < 1 || nivel > 3);
    return nivel;
}

vector<string> lerPalavras(const string& nomeFicheiro) {
    vector<string> palavras;
    ifstream ficheiro(nomeFicheiro);
    string palavra;
    while (ficheiro >> palavra) {
        if (palavra.length() == 5)
            palavras.push_back(palavra);
    }
    return palavras;
}

void Jogar(int nivel) {
    vector<string> palavras = lerPalavras("termo.txt");
    if (palavras.empty()) {
        cout << "Erro: ficheiro de palavras vazio ou inexistente.\n";
        return;
    }

    int tentativas = 6 + (nivel - 1) * 3;
    string palavraSecreta = palavras[rand() % palavras.size()];
    string tentativa;

    while (tentativas--) {
        cout << "\nTentativas restantes: " << tentativas + 1 << endl;
        cout << "Palpite: ";
        cin >> tentativa;

        if (tentativa.length() != 5) {
            cout << "A palavra deve ter 5 letras.\n";
            continue;
        }

        for (int i = 0; i < 5; ++i) {
            if (tentativa[i] == palavraSecreta[i]) {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10);
            } else if (palavraSecreta.find(tentativa[i]) != string::npos) {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 14);
            } else {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 12);
            }
            cout << tentativa[i];
        }
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
        cout << endl;

        if (tentativa == palavraSecreta) {
            cout << "\nParabens! Acertaste!\n";
            return;
        }
    }

    cout << "\nFim de jogo. A palavra era: " << palavraSecreta << endl;
}

int main() {
    srand(time(0));
    setlocale(LC_ALL, "Portuguese");

    int escolha;
    cout << "1. Criar perfil\n2. Carregar perfil\nEscolha: ";
    cin >> escolha;

    if (escolha == 1)
        CriarPerfil();
    else if (escolha == 2) {
        if (!CarregarPerfil()) return 0;
    } else return 0;

    tocarMusica("gymnopedie.wav");

    while (true) {
        int opcao = MenuPrincipal();

        if (opcao == 1) {
            int nivel = EscolherNivel();
            Jogar(nivel);
        } else if (opcao == 2) {
            MostrarRegras();
        } else {
            pararMusica();
            break;
        }

        cout << "\nVoltar ao menu? (s/n): ";
        char voltar;
        cin >> voltar;
        if (tolower(voltar) != 's') break;
    }

    cout << "\nObrigado por jogar, " << nomeJogador << "!\n";
    return 0;
}
