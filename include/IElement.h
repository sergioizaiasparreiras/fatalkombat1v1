#pragma once

#include <string>

class Player;


/**
 * @class Element
 * @brief Interface abstrata para todos os Elementos (personagens) do jogo.
 *
 * Esta classe é a base do Princípio Aberto/Fechado (O do SOLID).
 * O núcleo do jogo (Game, Player) depende desta abstração, não de
 * classes concretas como 'FireElement'. Isso nos permite adicionar novos
 * elementos (ex: 'PoisonElement') sem NUNCA alterar o código da classe 'Game'.
 */
class IElement{

    virtual ~Element() = default;


    // "const = 0" significa que é uma função virtual pura (abstrata).
    virtual std::string getName() = const = 0;
    virtual int getBaseHealth() = const = 0;
    virtual int getBaseArmor() = const = 0;
    virtual int getBasePower() = const = 0;
    virtual int getBaseSpeed() = const = 0;
    virtual int getBaseEnergy() = const = 0;
    
    virtual void applyPassive(Player& self ) = 0;

    virtual int chooseAction(Player& self, Player& enemy) = 0;

};