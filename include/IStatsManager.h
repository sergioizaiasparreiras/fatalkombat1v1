#pragma once 
#include "IElement.h"

/**
 * @interface IStatsManager
 * @brief Contrato para persistência de dados(Salvar/Carregar).
 * ** Isola a lógica de arquivos. O jogo não sabe se está salvando um .txt, SQL ou Nuvem.
 */
class IStatsManager{
public: 
    virtual ~IStatsManager() = default;


    // Registra o resultado de uma partida
    virtual void recordMatch(IElement* winner, IElement* loser) = 0;

    // Exibe o histórico completo
    virtual void showAllStats() = 0;

};