#include "WaterElement.h"
#include "Player.h"
#include <iostream>

/**
 * @file WaterElement.cpp
 * @brief Implementação CONCRETA do kit de Elemento ÁGUA.
 * * Responsabilidade: Encapsular toda a lógica, stats e IA de sustentação e defesa da Água.
 * * [SOLID - O] Princípio Aberto/Fechado: Implementa o contrato IElement.
 */


// Retorna o nome da classe para ser exibido na UI e em logs.
std::string WaterElement::getName() const { return "Water"; }

// Define o pool de vida inicial (Maior pool devido ao foco defensivo).
int WaterElement::getBaseHealth() const { return 120; }

// Define o valor base de defesa.
int WaterElement::getBaseArmor() const { return 6; }

// Define o valor base de ataque (Geralmente mais baixo, foco em sustentação).
int WaterElement::getBasePower() const { return 24; }

// Define a velocidade de ação base.
int WaterElement::getBaseSpeed() const { return 10; }

// Define a energia inicial.
int WaterElement::getBaseEnergy() const { return 10; }

/**
 * @brief Executa a lógica passiva do Elemento.
 * * (Placeholder: A passiva original da Água pode ser um Lifesteal ou Regen por turno).
 * @param self Referência ao Player que possui este Elemento.
 */
void WaterElement::applyPassive(Player& self) {
    // Lógica de passiva (Exemplo: Regen de 5 HP por turno)
}


/**
 * @brief Executa a Habilidade 1: Wave.
 * * Ação: Dano baixo com um efeito de sustentação (cura).
 * @param caster Player que executa a ação.
 * @param target Player que recebe o dano.
 */
void WaterElement::castAbility1(Player& caster, Player& target) {
    if (caster.useEnergy(1)) {
        std::cout << "Water uses Wave!" << std::endl;
        target.takeDamage(24);
        caster.heal(6); // Passiva embutida: Retorna HP ao lançador
    } else std::cout << "Not enough energy!" << std::endl;
}

/**
 * @brief Executa a Habilidade 2: Barrier.
 * * Ação: Aplica um status defensivo (Shielded) ao caster.
 * @param caster Player que executa a ação.
 * @param target Player (não usado, pois é uma habilidade de buff).
 */
void WaterElement::castAbility2(Player& caster, Player& target) {
    if (caster.useEnergy(4)) {
        std::cout << "Water uses Barrier!" << std::endl;
        // Aplica o status Shielded (cuja lógica deve ser tratada em Player::takeDamage)
        caster.applyStatus("Shielded", 3); 
    } else std::cout << "Not enough energy!" << std::endl;
}

/**
 * @brief Executa a Habilidade 3: Tsunami (Ultimate).
 * * Ação: Alto dano com alto efeito de sustentação (cura).
 * @param caster Player que executa a ação.
 * @param target Player que recebe o dano.
 */
void WaterElement::castAbility3(Player& caster, Player& target) {
    if (caster.useEnergy(6)) {
        std::cout << "Water uses ULTIMATE: Tsunami!" << std::endl;
        target.takeDamage(110);
        caster.heal(30); // Grande cura para manter a sustentação
    } else std::cout << "Not enough energy!" << std::endl;
}

/**
 * @brief Determina a melhor ação para a Água em um turno (Lógica IA).
 * * A Estratégia é defensiva e foca em manter o Shielded ativo.
 * @param self O Player controlado pela IA.
 * @param enemy O Player adversário.
 * @return O ID da ação a ser executada (1=ATK, 2=DEF, 3=H1, 4=H2, 5=H3).
 */
int WaterElement::chooseAction(Player& self, Player& enemy) {
    // Prioridade 1: Se não tenho escudo E tenho energia, uso a Hab 2 (Barrier)
    if (self.getEnergy() >= 4 && self.getStatus() != "Shielded") return 4;
    
    // Prioridade 2: Se a vida está baixa e tenho energia, uso a Ult (Cura Máxima)
    if (self.getEnergy() >= 6 && self.getHealth() < 60) return 5;
    
    // Senão, ataque básico
    return 1;
}