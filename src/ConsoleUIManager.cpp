#include "ConsoleUIManager.h"
#include <iostream>
#include <cstdlib> // Necessário para a função system()

/**
 * @file ConsoleUIManager.cpp
 * @brief Implementação CONCRETA da interface IUIManager.
 * * Responsabilidade: Traduzir as chamadas da lógica de jogo (Game) em 
 * comandos de entrada e saída (I/O) específicos para o console/terminal (std::cout/std::cin).
 * Esta classe é o 'plugin' de UI do nosso sistema.
 */

// ----------------------------------------------------------------------
// MÉTODOS DE CONTROLE (Obrigatórios pela IUIManager)
// ----------------------------------------------------------------------

/**
 * @brief Limpa a tela do terminal.
 * * Implementação concreta para a funcionalidade cross-platform de limpeza de tela.
 * A classe Game chama este método quando precisa atualizar a visualização, 
 * sem se preocupar com qual SO está sendo usado.
 */
void ConsoleUIManager::clearScreen() {
    #ifdef _WIN32
        system("CLS"); // Windows (MSVC)
    #else
        system("clear"); // Unix/Linux/Mac (GCC/Clang)
    #endif
}

/**
 * @brief Exibe o cabeçalho do menu de ações para o jogador atual.
 * * Este método é chamado internamente antes de solicitar uma ação ao usuário.
 * Ele usa o IElement* encapsulado no Player para obter o nome do personagem.
 * @param player Referência para o Player ativo.
 */
void ConsoleUIManager::displayMenu(Player& player) {
    std::cout << "\n=== [" << player.getElement()->getName() << "'s Turn] ===\n";
    std::cout << "Health: " << player.getHealth() << " | Energy: " << player.getEnergy() << "\n";
    std::cout << "--------------------------------\n";
    std::cout << "(1) Attack   (2) Guard\n";
    std::cout << "(3) Skill 1  (4) Skill 2\n";
    std::cout << "(5) Ultimate (6) Surrender\n";
    std::cout << "Choose action: ";
}

/**
 * @brief Solicita e captura a ação desejada pelo usuário no terminal.
 * * Implementação concreta do INPUT de usuário.
 * @param player Referência para o Player ativo, usado para exibir o menu correto.
 * @return O número inteiro da ação escolhida.
 */
int ConsoleUIManager::getPlayerAction(Player& player) {
    displayMenu(player);
    int choice;
    std::cin >> choice;
    // O ideal seria adicionar validação robusta de entrada aqui.
    return choice;
}

/**
 * @brief Exibe o estado vital atual dos dois jogadores (o HUD).
 * * Este método é chamado pelo Game após cada ação ou atualização de turno.
 * @param p1 Referência para o Jogador 1.
 * @param p2 Referência para o Jogador 2.
 */
void ConsoleUIManager::displayGameState(Player& p1, Player& p2) {
    // Note que acessamos os dados do elemento (nome) via Player->getElement()
    std::cout << "PLAYER 1 [" << p1.getElement()->getName() << "]\n";
    std::cout << "HP: " << p1.getHealth() << " | EN: " << p1.getEnergy() 
              << " | STS: " << p1.getStatus() << "\n\n";
              
    std::cout << "PLAYER 2 [" << p2.getElement()->getName() << "]\n";
    std::cout << "HP: " << p2.getHealth() << " | EN: " << p2.getEnergy() 
              << " | STS: " << p2.getStatus() << "\n";
    std::cout << "===================================\n";
}

/**
 * @brief Exibe uma mensagem simples de feedback (ex: dano causado, erro).
 * * Método genérico de output para que a lógica de jogo possa comunicar eventos.
 * @param message A string de texto a ser exibida.
 */
void ConsoleUIManager::displayMessage(std::string message) {
    std::cout << ">> " << message << std::endl;
}

/**
 * @brief Solicita ao usuário que escolha o Elemento inicial.
 * * Implementação específica para a tela de seleção de personagem via console.
 * @param playerNumber O número do jogador (1 ou 2) para personalização do prompt.
 * @return O ID inteiro do Elemento escolhido.
 */
int ConsoleUIManager::getElementChoice(int playerNumber) {
    std::cout << "\nPlayer " << playerNumber << ", Choose your Element:\n";
    std::cout << "1. Fire\n2. Water\nChoice: ";
    int c;
    std::cin >> c;
    // Em um sistema final, esta função chamaria drawCharacterSelectScreen()
    return c;
}

/**
 * @brief Exibe a mensagem de vitória ao final da partida.
 * * É chamado pelo Game após a condição de vitória ser satisfeita.
 * @param winnerName O nome do Elemento vencedor.
 */
void ConsoleUIManager::displayEndGame(std::string winnerName) {
    std::cout << "\n***********************************\n";
    std::cout << "       VICTORY FOR " << winnerName << "!\n";
    std::cout << "***********************************\n";
}