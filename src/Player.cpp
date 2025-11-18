#include "Player.h"
#include <iostream> // Apenas para debug se necessário
#include <utility>  // Necessário para std::move

/**
 * @file Player.cpp
 * @brief Implementação da classe Player (Gerenciador de Estado).
 * * [SOLID - S] Responsabilidade Única: Esta classe contém a lógica central 
 * de como os atributos do jogador (HP, EN, Status) mudam, independentemente 
 * de qual habilidade ou Elemento causou a mudança.
 */

/**
 * @brief Construtor da classe Player.
 * * [Composição/Injeção de Dependência]: O Player recebe a posse (std::move) 
 * de um objeto IElement, que define as regras e atributos base do personagem.
 * @param elem O kit de Elemento do qual o Player é dono.
 */
Player::Player(std::unique_ptr<IElement> elem) 
    : element(std::move(elem)) // Transfere a posse do Elemento.
{
    // Inicializa os atributos de estado baseados nos valores fixos do Elemento
    this->health = element->getBaseHealth();
    this->power = element->getBasePower();
    this->armor = element->getBaseArmor();
    this->speed = element->getBaseSpeed();
    this->energy = element->getBaseEnergy();
    this->status = "Healthy";
    this->statusDuration = 0;
}

/**
 * @brief Aplica dano ao jogador, mitigando-o pela armadura e status de defesa.
 * @param amount O valor base do dano.
 */
void Player::takeDamage(int amount) {
    // Lógica de mitigação de dano (Armadura)
    int damage = amount - this->armor;
    if (damage < 0) damage = 0; // Evita que a armadura cure o jogador
    
    // Lógica de defesa (Guard)
    if (this->status == "Guarding") damage /= 2; // Reduz o dano pela metade
    
    this->health -= damage;
    if (this->health < 0) this->health = 0; // Garante que a vida não fique negativa (Encapsulamento)
}

/**
 * @brief Restaura pontos de vida.
 * @param amount O valor de cura.
 */
void Player::heal(int amount) {
    this->health += amount;
    // (Aqui seria o local ideal para lógica de cap de vida máxima)
}

/**
 * @brief Tenta consumir energia.
 * @param amount O custo da habilidade.
 * @return True se a energia foi consumida com sucesso; False se não foi possível.
 */
bool Player::useEnergy(int amount) {
    if (this->energy >= amount) {
        this->energy -= amount;
        return true; // Sucesso: Energia consumida
    }
    return false; // Falha: Energia insuficiente
}

/**
 * @brief Aplica um novo efeito de status ao jogador.
 * @param newStatus A string do novo status (ex: "Burning", "Stunned").
 * @param duration O tempo que o status durará em turnos.
 */
void Player::applyStatus(std::string newStatus, int duration) {
    this->status = newStatus;
    this->statusDuration = duration;
}

/**
 * @brief Lógica de passagem de tempo. Atualiza duração de status e regenera energia.
 * * É chamado pelo Game no final de cada rodada.
 */
void Player::updateStatusEffects() {
    if (statusDuration > 0) {
        statusDuration--;
        
        // --- Lógica de Dano Over Time (DoT) ---
        if (status == "Burning") {
            // Dano verdadeiro (ignora a lógica takeDamage para ser dano DoT garantido)
            this->health -= 10; 
        }
        
        // Reseta o status ao fim da duração
        if (statusDuration == 0) status = "Healthy";
    }
    
    // Regeneração passiva de energia (Regra base do jogo)
    this->energy++;
}

// ------------------------------------------
// --- Getters (Acesso de Leitura Seguro) ---
// ------------------------------------------

bool Player::isAlive() const { return health > 0; }
int Player::getHealth() const { return health; }
int Player::getEnergy() const { return energy; }
int Player::getPower() const { return power; }
int Player::getArmor() const { return armor; }
int Player::getSpeed() const { return speed; }
std::string Player::getStatus() const { return status; }

/**
 * @brief Permite que o Game acesse a interface IElement para chamar habilidades.
 * @return Um ponteiro bruto (raw pointer) para o Elemento.
 */
IElement* Player::getElement() const { return element.get(); }