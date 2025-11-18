#include "Game.h"
#include "FireElement.h"
#include "WaterElement.h"
#include <utility> // Necessário para std::move

/**
 * @file Game.cpp
 * @brief Implementação da classe Game (O Orquestrador).
 * * Responsabilidade: Controlar o fluxo do jogo, inicialização, loop principal, e regras de turno.
 * É o coração da lógica de alto nível.
 */

/**
 * @brief Construtor da classe Game.
 * * [SOLID - D] Injeção de Dependência: O Game recebe as interfaces (UI e Stats) prontas.
 * Ele não se preocupa em criá-las, garantindo que seja facilmente testável e flexível.
 * @param uiManager Ponteiro para a interface de UI.
 * @param statsManager Ponteiro para a interface de Persistência.
 */
Game::Game(IUIManager* uiManager, IStatsManager* statsManager) 
    : ui(uiManager), stats(statsManager) {}

/**
 * @brief Prepara o jogo, cria os jogadores e injeta os Elementos escolhidos.
 * * Lida com a criação de objetos concretos (Factory Pattern simples).
 * Transfere a posse (std::move) do Elemento recém-criado para o Player.
 */
void Game::initializeGame() {
    // 1. Configuração Player 1
    int choice1 = ui->getElementChoice(1);
    std::unique_ptr<IElement> elem1;
    if (choice1 == 1) elem1 = std::make_unique<FireElement>();
    else elem1 = std::make_unique<WaterElement>(); 
    // [Composição] Transfere a posse do elemento para o Player (destruindo o ponteiro temporário)
    player1 = std::make_unique<Player>(std::move(elem1));

    // 2. Configuração Player 2
    int choice2 = ui->getElementChoice(2);
    std::unique_ptr<IElement> elem2;
    if (choice2 == 1) elem2 = std::make_unique<FireElement>();
    else elem2 = std::make_unique<WaterElement>();
    player2 = std::make_unique<Player>(std::move(elem2));
}

/**
 * @brief Executa o loop principal de uma partida.
 */
void Game::run() {
    ui->clearScreen();
    initializeGame();
    
    // Loop Principal do Jogo: Roda enquanto pelo menos um jogador estiver vivo.
    while (!isGameOver()) {
        ui->clearScreen();
        ui->displayGameState(*player1, *player2);
        
        // Lógica de Velocidade: Define a ordem de ação (quem joga primeiro).
        Player* first = (player1->getSpeed() >= player2->getSpeed()) ? player1.get() : player2.get();
        Player* second = (first == player1.get()) ? player2.get() : player1.get();

        // Turno do primeiro
        performTurn(first, second);
        if (isGameOver()) break; // Checa condição de vitória
        
        // Turno do segundo
        performTurn(second, first);
        
        // Fim da rodada: Atualiza status (Burning, Guarding) e energia
        player1->updateStatusEffects();
        player2->updateStatusEffects();
    }

    // --- Lógica de Fim de Jogo e Persistência ---
    bool p1Alive = player1->isAlive();
    bool p2Alive = player2->isAlive();

    if (!p1Alive && !p2Alive) {
        // Trata caso de empate (Dupla eliminação por DoT, por exemplo)
        ui->displayEndGame("Draw");
    } else {
        Player* winner = p1Alive ? player1.get() : player2.get();
        Player* loser  = p1Alive ? player2.get() : player1.get();

        // [Polimorfismo] Acesso ao nome do Elemento via interface
        ui->displayEndGame(winner->getElement()->getName());
        
        // [SOLID - D/S] Delega a responsabilidade de salvar dados ao IStatsManager
        stats->recordMatch(winner->getElement(), loser->getElement());
    }

    stats->showAllStats(); // Mostra o histórico final
}

/**
 * @brief Executa o ciclo de ação de um jogador.
 * @param attacker O Player que está agindo.
 * @param defender O Player que está recebendo a ação.
 */
void Game::performTurn(Player* attacker, Player* defender) {
    // Regra de Jogo: Stun impede a ação
    if (attacker->getStatus() == "Stunned") {
        ui->displayMessage(attacker->getElement()->getName() + " is stunned and cannot act!");
        return;
    }

    // [Inversão de Dependência] Obtém a ação via IUIManager (não importa se é console ou IA)
    int action = ui->getPlayerAction(*attacker);

    switch(action) {
        case 1: // Attack (Básico)
            defender->takeDamage(attacker->getPower());
            ui->displayMessage("Attacked dealing damage!");
            break;
        case 2: // Guard (Defesa)
            attacker->applyStatus("Guarding", 1);
            ui->displayMessage("Entered defensive stance!");
            break;
        case 3: // Habilidade 1
            // [Polimorfismo] Chama o método certo na classe concreta (Fire, Water, etc.)
            attacker->getElement()->castAbility1(*attacker, *defender);
            break;
        case 4: // Habilidade 2
            attacker->getElement()->castAbility2(*attacker, *defender);
            break;
        case 5: // Habilidade 3 (Ultimate)
            attacker->getElement()->castAbility3(*attacker, *defender);
            break;
        case 6: // Surrender
            attacker->takeDamage(99999); // Auto-destruição para fim de jogo
            ui->displayMessage(attacker->getElement()->getName() + " surrendered.");
            break;
        default:
            ui->displayMessage("Invalid action, turn skipped!");
    }
    
    // Pequena pausa para leitura
    ui->displayMessage("Press any key to continue..."); 
}

/**
 * @brief Regra de jogo: Verifica se a partida terminou.
 * @return True se um ou ambos os jogadores estiverem mortos.
 */
bool Game::isGameOver() {
    return !player1->isAlive() || !player2->isAlive();
}