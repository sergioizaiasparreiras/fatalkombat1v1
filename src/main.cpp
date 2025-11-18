#include "Game.h"
#include "ConsoleUIManager.h" // A implementação concreta da UI
#include "FileStatsManager.h" // A implementação concreta das estatísticas

/**
 * @file main.cpp
 * @brief Ponto de Entrada principal da aplicação (Composition Root).
 * * Responsabilidade: Montar a arquitetura, instanciar as classes concretas 
 * e injetar as dependências nas classes que as consomem.
 */

int main() {
    // 1. Configuração das Dependências (Instanciação das Implementações Concretas)
    // Criamos os objetos que cumprirão os contratos IUIManager e IStatsManager.
    
    // Constrói a UI para o console.
    ConsoleUIManager ui;
    
    // Constrói o gerenciador de persistência de dados.
    FileStatsManager stats("Balance.txt");

    // 2. Inicialização do Jogo
    // [SOLID - D] Injeção de Dependência em Ação:
    // O Game (classe de alto nível) recebe as interfaces (ponteiros) das classes
    // que ele precisa. Ele não tem que saber que é o Console ou o File que está sendo usado.
    Game game(&ui, &stats);

    // 3. Execução
    // Inicia o ciclo de vida do jogo (o loop principal).
    game.run();

    return 0;
}