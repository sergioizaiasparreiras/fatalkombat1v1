#include "FireElement.h"
#include "Player.h"
#include <iostream> 

/**
 * @file FireElement.cpp
 * @brief Implementação CONCRETA do kit de Elemento FOGO.
 * * [SOLID - O] Princípio Aberto/Fechado: Esta classe fornece o 'como'
 * para o contrato IElement, encapsulando toda a lógica, stats e IA do Fogo.
 */


// Retorna o nome da classe para ser exibido na UI e em logs.
std::string FireElement::getName() const { return "Fire"; }

// Define o pool de vida inicial (Hardcoded como regra da classe).
int FireElement::getBaseHealth() const { return 100; }

// Define o valor base de ataque.
int FireElement::getBasePower() const { return 30; }

// Define o valor base de defesa.
int FireElement::getBaseArmor() const { return 3; }

// Define a velocidade de ação base.
int FireElement::getBaseSpeed() const { return 12; }

// Define a energia inicial.
int FireElement::getBaseEnergy() const { return 10; }

/**
 * @brief Executa a lógica passiva do Elemento.
 * * (No-op para Fogo no início do turno, pois o Burning é aplicado por habilidade).
 * @param self Referência ao Player que possui este Elemento.
 */
void FireElement::applyPassive(Player& self) {
    // Passive logic (Placeholder)
}


/**
 * @brief Executa a Habilidade 1: Blast.
 * * Ação: Dano médio com aplicação garantida de Burning (DoT).
 * @param caster Player que executa a ação.
 * @param target Player que recebe o dano.
 */
void FireElement::castAbility1(Player& caster, Player& target) {
    // Verifica a energia antes de executar a ação (Princípio Fail-Fast)
    if (caster.useEnergy(2)) {
        std::cout << "Fire uses Blast!" << std::endl;
        target.takeDamage(40);
        target.applyStatus("Burning", 2); 
    } else {
        std::cout << "Not enough energy for Blast!" << std::endl;
    }
}

/**
 * @brief Executa a Habilidade 2: Flame Thrower.
 * * Ação: Dano e Stun Condicional (Combo).
 * @param caster Player que executa a ação.
 * @param target Player que recebe o dano.
 */
void FireElement::castAbility2(Player& caster, Player& target) {
    if (caster.useEnergy(3)) {
        std::cout << "Fire uses Flame Thrower!" << std::endl;
        target.takeDamage(35);
        
        // Lógica única: Se o alvo já está sob Burning, aplica Stun
        if (target.getStatus() == "Burning") {
            target.applyStatus("Stunned", 2);
            std::cout << "Target was Stunned by the heat!" << std::endl;
        } else {
            target.applyStatus("Burning", 2); // Caso contrário, aplica Burning
        }
    } else {
        std::cout << "Not enough energy!" << std::endl;
    }
}

/**
 * @brief Executa a Habilidade 3: Rain of Fire (Ultimate).
 * * Ação: Alto dano explosivo com DoT.
 * @param caster Player que executa a ação.
 * @param target Player que recebe o dano.
 */
void FireElement::castAbility3(Player& caster, Player& target) {
    if (caster.useEnergy(6)) {
        std::cout << "Fire uses ULTIMATE: Rain of Fire!" << std::endl;
        target.takeDamage(120);
        target.applyStatus("Burning", 2);
    } else {
        std::cout << "Not enough energy!" << std::endl;
    }
}


/**
 * @brief Determina a melhor ação para o Fogo em um turno (Lógica IA).
 * * A Estratégia é agressiva e foca em combos de Stun.
 * @param self O Player controlado pela IA.
 * @param enemy O Player adversário.
 * @return O ID da ação a ser executada (1=ATK, 2=DEF, 3=H1, 4=H2, 5=H3).
 */
int FireElement::chooseAction(Player& self, Player& enemy) {
    // Prioridade 1: Usar Hab 2 (Stun) se o inimigo já estiver queimando (Combo)
    if (self.getEnergy() >= 3 && enemy.getStatus() == "Burning") return 4;
    
    // Prioridade 2: Usar Ult (Hab 3) se a energia for suficiente (Finalizador)
    if (self.getEnergy() >= 6) return 5;
    
    // Prioridade 3: Usar Hab 1
    if (self.getEnergy() >= 2) return 3;
    
    // Se não tiver energia para nada, ataque básico
    return 1;
}