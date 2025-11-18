#pragma once

#include "IStatsManager.h"
#include <string>

/**
 * @file FileStatsManager.h
 * @brief Declaração da classe FileStatsManager.
 * * * [SOLID - D/S] Responsabilidade: Implementar o contrato IStatsManager,
 * gerindo exclusivamente a persistência de dados (I/O de arquivo).
 * É a classe que concretiza a abstração de persistência.
 */
class FileStatsManager : public IStatsManager {
private:
    /**
     * @brief Atributo interno que armazena o nome do arquivo de estatísticas
     * (ex: "Balance.txt").
     */
    std::string filename;
    
public:
    /**
     * @brief Construtor que recebe o nome do arquivo de persistência.
     * @param fname O nome do arquivo a ser usado para salvar/carregar dados.
     */
    FileStatsManager(std::string fname);

    /**
     * @brief Implementa o método abstrato IStatsManager::recordMatch.
     * * Responsabilidade: Formatar os dados do vencedor e perdedor e gravar
     * o resultado no arquivo, utilizando o modo append (adicionar ao final).
     * @param winner Ponteiro para o IElement vencedor.
     * @param loser Ponteiro para o IElement perdedor.
     */
    void recordMatch(IElement* winner, IElement* loser) override;

    /**
     * @brief Implementa o método abstrato IStatsManager::showAllStats.
     * * Responsabilidade: Ler o arquivo de histórico e exibir seu conteúdo
     * para o usuário no console.
     */
    void showAllStats() override;
};