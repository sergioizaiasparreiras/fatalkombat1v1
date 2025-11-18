#pragma once

#include "IUIManager.h"
#include "Player.h" // Necessário para referenciar o tipo Player

/**
 * @file ConsoleUIManager.h
 * @brief Declaração da classe ConsoleUIManager.
 * * [SOLID - D] Módulo de Baixo Nível: Esta classe é a implementação CONCRETA 
 * do contrato IUIManager, gerenciando a entrada e saída (I/O) via console/terminal.
 * O Game (alto nível) se comunica com ela apenas através da interface IUIManager.
 */
class ConsoleUIManager : public IUIManager {
public:
    /**
     * @brief Sobrescreve (override) o método para limpar a visualização do terminal.
     */
    void clearScreen() override;

    /**
     * @brief Sobrescreve o método para desenhar o menu de opções do jogador no console.
     * @param player O jogador ativo.
     */
    void displayMenu(Player& player) override;

    /**
     * @brief Sobrescreve o método para capturar a ação (input) do usuário.
     * @param player O jogador ativo.
     * @return O ID inteiro da ação escolhida.
     */
    int getPlayerAction(Player& player) override;

    /**
     * @brief Sobrescreve o método para desenhar o HUD dos dois jogadores (o estado do jogo).
     * @param p1 Jogador 1.
     * @param p2 Jogador 2.
     */
    void displayGameState(Player& p1, Player& p2) override;

    /**
     * @brief Sobrescreve o método para exibir uma mensagem simples de feedback no terminal.
     * @param message A mensagem a ser exibida.
     */
    void displayMessage(std::string message) override;

    /**
     * @brief Sobrescreve o método para capturar a escolha inicial de Elemento do usuário.
     * @param playerNumber O número do jogador.
     * @return O ID inteiro do Elemento escolhido.
     */
    int getElementChoice(int playerNumber) override;

    /**
     * @brief Sobrescreve o método para exibir a mensagem de vitória ao final da partida.
     * @param winnerName O nome do Elemento vencedor.
     */
    void displayEndGame(std::string winnerName) override;
};