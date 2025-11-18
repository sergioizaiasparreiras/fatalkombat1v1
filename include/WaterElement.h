#pragma once

#include "IElement.h"

/**
 * @class WaterElement
 * @brief Implementação concreta da interface Element para a "Water".
 */
class WaterElement : public IElement {
public:
    //-------- implementacao dos metodos de atributos base ----------
    std::string getName() const override;
    int getBaseHealth() const override;
    int getBaseArmor() const override;
    int getBasePower() const override;
    int getBaseSpeed() const override;
    int getBaseEnergy() const override;

    //-------- implementacao das habilidades ---------------
    void castAbility1(Player& caster, Player& target) override;
    void castAbility2(Player& caster, Player& target) override;
    void castAbility3(Player& caster, Player& target) override;

    //-------- implementacao da logica do jogo ------------
    void applyPassive(Player& self) override;
    int chooseAction(Player& self, Player& target) override;
};
