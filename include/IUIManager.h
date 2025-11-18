#pragma once
#include <string>
#include "Player.h"



/**
 * @interface IUIManager
 * @brief Contrato para qualuqer sistema de Inferface de Usuário.
 * * [SOLID - D] Inversão de Dependência:
 * O jogo dependerá desta abstração, não do 'ConsoleUIManager'.
 * Isso permite mudar para uma UI Gráfica (GUI) no futuro, sem quebrar o jogo.
 */

class IUIManager{
public:

    virtual ~IUIManager() = default;

    //Método puramente visuais (Output)
    virtual void clearScreen() = 0;
    virtual void displayMenu(Player& player) = 0;
    virtual void displayGameState(Player& p1, Player& p2) = 0;
    virtual void displayMessage(std::string messege) = 0;
    virtual void displayEndGame(std::string winnerName) = 0;

    //Métodos de Entrada (Input)
    virtual int getPlayerAction(Player& player) = 0;
    virtual int getElementChoice(int playerNumber) = 0;

};