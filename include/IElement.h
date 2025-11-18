#pragma once

#include <string>

class Player;

/**
 * @interface IElement
 * @brief Interface abstrata para todos os Elementos (personagens) do jogo.
 */
class IElement {
public:
    virtual ~IElement() = default;

    virtual std::string getName() const = 0;
    virtual int getBaseHealth() const = 0;
    virtual int getBaseArmor() const = 0;
    virtual int getBasePower() const = 0;
    virtual int getBaseSpeed() const = 0;
    virtual int getBaseEnergy() const = 0;

    virtual void applyPassive(Player& self) = 0;

    // Métodos que representam habilidades (são chamados em Game.cpp)
    virtual void castAbility1(Player& caster, Player& enemy) = 0;
    virtual void castAbility2(Player& caster, Player& enemy) = 0;
    virtual void castAbility3(Player& caster, Player& enemy) = 0;

    virtual int chooseAction(Player& self, Player& enemy) = 0;
};