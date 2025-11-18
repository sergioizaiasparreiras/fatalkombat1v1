#include "FileStatsManager.h"
#include <iostream>
#include <fstream> // Biblioteca para manipulação de arquivos

/**
 * @file FileStatsManager.cpp
 * @brief Implementação CONCRETA da interface IStatsManager.
 * * Responsabilidade: Gerenciar a persistência de dados (leitura e escrita em arquivo).
 * Esta classe é o 'plugin' que lida com o sistema de arquivos (o disco).
 */

/**
 * @brief Construtor da classe FileStatsManager.
 * * [Injeção de Dependência Implícita]: Recebe o nome do arquivo, desacoplando o código
 * da necessidade de saber onde o arquivo está ou como ele se chama.
 * @param fname O nome do arquivo onde as estatísticas serão salvas (ex: "Balance.txt").
 */
FileStatsManager::FileStatsManager(std::string fname) : filename(fname) {}

/**
 * @brief Grava o resultado de uma partida no arquivo de estatísticas.
 * * Cumpre o contrato IStatsManager::recordMatch.
 * * Abertura em modo 'append' garante que o histórico seja sempre adicionado ao final.
 * @param winner Ponteiro para o IElement vencedor.
 * @param loser Ponteiro para o IElement perdedor.
 */
void FileStatsManager::recordMatch(IElement* winner, IElement* loser) {
    // Abre o arquivo em modo 'append' (adicionar ao final)
    std::ofstream file;
    file.open(filename, std::ios::app); 
    
    if (file.is_open()) {
        // Grava os nomes dos elementos (obtidos via interface IElement*)
        file << "Match Result: Winner [" << winner->getName() 
             << "] vs Loser [" << loser->getName() << "]\n";
        file.close();
    } else {
        // Erro de I/O: Impede que o jogo continue sem avisar sobre a falha de salvamento
        std::cerr << "Error: Could not save stats to " << filename << std::endl;
    }
}

/**
 * @brief Lê e exibe todo o histórico de partidas do arquivo para o console.
 * * Cumpre o contrato IStatsManager::showAllStats.
 * * Responsabilidade: Lógica de leitura do disco.
 */
void FileStatsManager::showAllStats() {
    std::cout << "\n--- Historical Stats ---\n";
    std::string line;
    // Abre o arquivo para leitura
    std::ifstream file(filename); 
    
    if (file.is_open()) {
        while (getline(file, line)) {
            // Exibe o histórico linha por linha
            std::cout << line << "\n";
        }
        file.close();
    } else {
        // Feedback para o usuário caso o arquivo ainda não exista ou esteja inacessível
        std::cout << "No stats recorded yet.\n";
    }
}