                         // Bibliotecas utilizadas
#include <iostream>     // Para entrada e saída (cin, cout)
#include <vector>       // Para usar o tipo vector (vetores dinâmicos)
#include <windows.h>    // Para funções do Windows (ex: mudar cor no terminal)
#include <mmsystem.h>   // Para tocar músicas (API multimedia do Windows)
#include <string>       // Para trabalhar com strings0o´l,l
#include <ctime>        // Para gerar números aleatórios com base na hora atual
#include <fstream>      // Para manipulação de ficheiros (leitura e escrita)
#pragma comment(lib, "winmm.lib") // Liga a biblioteca para tocar sons com PlaySound

using namespace std;

// Variável global para armazenar o nome do utilizador atual
string currentUser;

// Criação do perfil do utilizador
void CPerfil() {
    cout << "Username: ";
    cin >> currentUser;

    string filename = currentUser + ".txt";

    // Verifica se o ficheiro já existe
    ifstream file(filename.c_str());
    if (!file.good()) {  // Se não existe, cria
        ofstream profile(filename.c_str());
        profile << "Perfil de " << currentUser << endl;
        profile.close();
        cout << "Ficheiro criado com sucesso!\n";
        Sleep (100);
    } else {
        cout << "Bem-vindo de volta, " << currentUser << "!\n";
        Sleep (100); 
    }
}

// Escreve texto no perfil (append)
void EPerfil(string teste) {
    string filename = currentUser + ".txt";
    ofstream profile(filename.c_str(), ios::app); // Abre em modo append
    profile << teste << endl;
    profile.close();
}

// Lê e mostra o conteúdo do perfil
void LPerfil() {
    string filename = currentUser + ".txt";
    ifstream ler(filename.c_str());
    string linha;

    while (getline(ler, linha)) {
        cout << linha << endl;
    }

    ler.close();
}

// Códigos de cor para terminal
const int GREEN = 10;
const int YELLOW = 14;
const int RED = 12;
const int RESET = 7;

// Imprime uma letra com cor no terminal
void coloreLetra(int cor, char letra){

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, cor);
    cout << letra;
    SetConsoleTextAttribute(hConsole, RESET); // Volta à cor padrão
}

// Compara a tentativa do jogador com a palavra correta e mostra o resultado com cores
void Resultado(string tentativa, string palavra){
    vector<bool> usada(5, false);    // Marca letras já usadas
    vector<int> cores(5, RED);       // Inicialmente todas são vermelhas

    // Verifica acertos exatos (letra certa no lugar certo)
    for (int i = 0; i < 5; i++) {
        if (tentativa[i] == palavra[i]) {
            cores[i] = GREEN;
            usada[i] = true;
        }
    }

    // Verifica letras corretas no lugar errado (amarelo)
    for (int i = 0; i < 5; i++) {
        if (cores[i] == RED) {
            for (int j = 0; j < 5; j++) {
                if (!usada[j] && tentativa[i] == palavra[j]) {
                    cores[i] = YELLOW;
                    usada[j] = true;
                    break;
                }
            }
        }
    }

    // Imprime a tentativa com cores
    for (int i = 0; i < 5; i++) {
        coloreLetra(cores[i], tentativa[i]);
    }
    cout << endl;
}

// Lê palavras de um ficheiro de texto
vector<string> lerPalavrasDoFicheiro(string nomeFicheiro) {
    vector<string> palavras;
    ifstream ficheiro(nomeFicheiro.c_str());  
    string palavra;

    if (!ficheiro) {
        cout << "Erro ao abrir o ficheiro " << nomeFicheiro << endl;
        return palavras;
    }

    while (ficheiro >> palavra) {
        if (palavra.length() == 5) {
            palavras.push_back(palavra); // Só adiciona palavras de 5 letras
        }
    }

    ficheiro.close();
    return palavras;
}

// Menu principal
int Menu() {
    int opcao;
    do {
        system("cls"); // Limpa o ecrã
        cout << "=====================================\n";
        cout << "||        JOGO TERMO em C++        ||\n";
        cout << "||     === Trabalho Final ===      ||\n";
        cout << "||                                 ||\n";
        cout << "|| Pedro Lacerda  Nº18 - 10ºJ      ||\n";
    	cout << "|| Rodrigo Leitão Nº22 - 10ºJ      ||\n";
        cout << "|| Silvia Santos  Nº26 - 10ºJ      ||\n";
        cout << "=====================================\n\n";

        cout << "1. Jogar\n";
        cout << "2. Regras\n";
        cout << "3. Conquistas\n";
        cout << "4. Musicas\n";
        cout << "5. Sair\n";
        cout << "Escolhe uma opção: ";

        cin >> opcao;

        if (opcao == 3) {
            system("cls");
            cout << "=== Conquistas de " << currentUser << " ===\n\n";
            LPerfil();
            system("pause");
        }

        // Protege contra entrada inválida
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            opcao = 0;
            system("cls");
        }
    } while (opcao < 1 || opcao > 5);

    return opcao;
}

// Funções que tocam músicas diferentes para cada situação ou nível
void musicamenu() { PlaySound(TEXT("gymnopedie.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP); Sleep(50); }
void musicanivelfacil() { PlaySound(TEXT("nivelfacil.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP); Sleep(100); }
void pigstep() { PlaySound(TEXT("pigstep.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP); Sleep(100); }
void lvl_insane() { Sleep(100); PlaySound(TEXT("pigstep_doom2.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP); }
void level_2() { Sleep(100); PlaySound(TEXT("03---resurrections.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP); }
void vitoria() { Sleep(100); PlaySound(TEXT("level_up2.wav"), NULL, SND_FILENAME | SND_ASYNC); }
void mysterySong() { Sleep(100); PlaySound(TEXT("the-adults-are-talking-official-audio.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP); }
void musicaextra() { Sleep(100); PlaySound(TEXT("anticipation_x_EA"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP); }

// Mostra as regras do jogo
void regras() {
    system("cls");
    cout << "===================================================\n";
    cout << "                   REGRAS DO JOGO                  \n";
    cout << "===================================================\n";
    cout << "| O objetivo é descobrir palavras de 5 letras.    |\n";
    cout << "|                                                 |\n";
    cout << "| Existem 3 níveis de dificuldade:                |\n";
    cout << "|                                                 |\n";
    cout << "| 1. Fácil  | 1 palavra secreta   (6 tentativas)  |\n";
    cout << "| 2. Médio  | 2 palavras secretas (9 tentativas)  |\n";
    cout << "| 3. Difícil| 4 palavras secretas (12 tentativas) |\n";
    cout << "|                                                 |\n";
    cout << "| Cores das letras:                               |\n";
    cout << "|   - \x1b[32mVERDE\x1b[0m  -> Letra certa no lugar certo        |\n";
	cout << "|   - \x1b[33mAMARELO\x1b[0m -> Letra certa no lugar errado      |\n";
    cout << "|   - \x1b[31mVERMELHO\x1b[0m -> Letra errada                    |\n";
    cout << "===================================================\n";
    system("pause");
}

// Função principal do jogo
void Jogar(int numeroPalavras) {
    vector<string> palavras = lerPalavrasDoFicheiro("termo.txt");

    if (palavras.size() < numeroPalavras) {
        cout << "Faltam palavras no ficheiro!" << endl;
        return;
    }

    // Seleciona palavras secretas aleatórias e únicas
    vector<string> secretas;
    while ((int)secretas.size() < numeroPalavras) {
        string p = palavras[rand() % palavras.size()];
        bool jaExiste = false;

        for (int i = 0; i < (int)secretas.size(); i++) {
            if (secretas[i] == p) {
                jaExiste = true;
                break;
            }
        }
        if (!jaExiste) {
            secretas.push_back(p);
        }
    }

    vector<int> acertou(numeroPalavras, 0); // Marca palavras acertadas
    int restantes = numeroPalavras; // Contador de palavras por adivinhar
    int tentativas;

    // Define o número de tentativas conforme dificuldade
    if (numeroPalavras == 1) tentativas = 6;
    else if (numeroPalavras == 2) tentativas = 9;
    else if (numeroPalavras == 4) tentativas = 12;
    else tentativas = 10;

    string tentativa;
    cout << "\nForam selecionadas " << numeroPalavras << " palavras de 5 letras. Boa sorte!" << endl;

    while (tentativas > 0 && restantes > 0) {
        cout << "\nTentativa (" << tentativas << " restantes): ";
        cin >> tentativa;

        if (tentativa.length() != 5) {
            cout << "A palavra deve ter 5 letras." << endl;
            continue;
        }

        bool acertouPalavra = false;

        // Mostra os resultados com cores
        for (int i = 0; i < numeroPalavras; i++) {
            if (acertou[i] == 0) {
                Resultado(tentativa, secretas[i]);
            }
        }

        // Verifica se a tentativa foi correta
        for (int i = 0; i < numeroPalavras; i++) {
            if (acertou[i] == 0 && tentativa == secretas[i]) {
                acertou[i] = 1;
                restantes--;
                acertouPalavra = true;
            }
        }

        if (acertouPalavra) {
            cout << "Acertaste uma palavra!" << endl;
        }

        tentativas--;
    }

    // Mostra o resultado final
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (restantes == 0) {
        SetConsoleTextAttribute(hConsole, GREEN);
        cout << "\nParabéns! Acertaste todas as palavras!" << endl;
        vitoria();
        EPerfil("Nivel " + to_string(numeroPalavras) + " completado");
    } else {
        SetConsoleTextAttribute(hConsole, RED);
        cout << "\nPerdeste! As palavras eram: ";
        for (int i = 0; i < (int)secretas.size(); i++) {
            cout << secretas[i] << " ";
        }
        cout << endl;
    }
    SetConsoleTextAttribute(hConsole, RESET);
}

// Permite escolher o nível de dificuldade
int Nivel() {
    int nivel;
    do {
        system("cls");
        cout << "|=======================|\n";
        cout << "||      Níveis         ||\n";
        cout << "|=======================|\n";
        cout << "|1. Fácil (Termo normal)|\n";
        cout << "|2. Médio (Dueto)       |\n";
        cout << "|3. Difícil (Quarteto)  |\n";
        cout << "|4. Especial (?)        |\n";
        cout << "=========================\n";
        cout << "Escolha o nível: ";
        cin >> nivel;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            nivel = 0;
        }
    } while (nivel < 1 || nivel > 4);

    return nivel;
}

// Menu para escolher músicas manualmente
void Musicas() {
    int opc;
    system("cls");
    cout << "==========================================\n";
    cout << "|                  Musicas               |\n";
    cout << "|(1) Nivel 1 (gymnopedie)                |\n";
    cout << "|(2) Nivel 2 (Resurrections)             |\n";
    cout << "|(3) Nivel 3 (Pigstep)                   |\n";
    cout << "|(4) Nivel 4 (DOOM PIGSTEP)              |\n";
    cout << "|(5) Vitória (level up)                  |\n";
    cout << "|(6) Enemy Aproaching & Anticipation     |\n";
    cout << "|(7) Secreta                             |\n";
    cout << "==========================================\n";
    cin >> opc;
	// Escolhe apresenta o nivel
    if (opc == 1) musicanivelfacil();
    else if (opc == 2) level_2();
    else if (opc == 3) pigstep();
    else if (opc == 4) lvl_insane();
    else if (opc == 5) vitoria();
    else if (opc == 6) musicaextra();
    else if (opc == 7) mysterySong();
	
}

// Função principal
int main() {
    setlocale(LC_ALL, "Portuguese"); // Suporte a acentuação
    srand((unsigned)time(0)); // Inicializa aleatoriedade

    CPerfil();  // Cria ou carrega o perfil

    while (true) {
        musicamenu(); // Música de fundo do menu
        int opcao = Menu(); // Mostra o menu principal

        // Dependendo da opção escolhida
        if (opcao == 1) {
            int nivel = Nivel();
            if (nivel == 1) { musicanivelfacil(); Jogar(1); }
            else if (nivel == 2) { level_2(); Jogar(2); }
            else if (nivel == 3) { pigstep(); Jogar(4); }
            else if (nivel == 4) { lvl_insane(); Jogar(5); }
        }
        else if (opcao == 2) { regras(); }
        else if (opcao == 5) {
            cout << "Saindo doº jogo...\n";
            break;
        }
        else if (opcao == 4) {

            Musicas();
        }

        // Pergunta se quer voltar ao menu
        cout << "\nVoltar ao menu principal? (s/n): ";
        char voltar;
        cin >> voltar;
        if (voltar != 's' && voltar != 'S') {
            break;
        }
    }

    return 0;
}

