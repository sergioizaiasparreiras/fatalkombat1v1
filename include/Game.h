#pragma once
#include <memory>
#include "Player.h"
#include "IUIManager.h"
#include "IStatsManager.h"

/**
 * @class Game
 * @brief O "Maestro" ou "Fachada" do sistema.
 * * Gerencia o fluxo principal (Game Loop), turnos e regras de vitória.
 * Conecta as camadas de UI, Dados e Lógica sem misturá-las.
 */
class Game {
private:
    std::unique_ptr<Player> player1;
    std::unique_ptr<Player> player2;
    
    // [Agregação] O Game USA a UI e Stats, mas não é dono deles (ponteiros brutos).
    IUIManager* ui;       
    IStatsManager* stats; 

    // Métodos auxiliares privados (Encapsulamento da lógica interna)
    void initializeGame();
    void performTurn(Player* attacker, Player* defender);
    bool isGameOver();

public:
    // O construtor exige as dependências vitais para o jogo rodar.
    Game(IUIManager* ui, IStatsManager* stats);
    
    // Único método público: inicia o loop principal.
    void run();
};