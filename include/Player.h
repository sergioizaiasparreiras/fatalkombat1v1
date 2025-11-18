#pragma once

#include <string>
#include <memory> //para std::unique_ptr
#include "IElement.h" // depende da abstração, nao da implementação

/**
 * @class Player
 * @brief Gerencia o estado de um jogador (vida, energia, status).
 *
 * Esta classe é um exemplo do Princípio da Responsabilidade Única (S).
 * Ela não sabe como as habilidades funcionam ou como o jogo é jogado;
 * ela apenas rastreia o estado atual de um jogador.
 */

class Player{
private:

    //------- atributos de estado ------------
    int health;
    int energy;
    int armor;
    int power;
    int speed;

    //------- atributos de status ------------

    std::string status;
    int statusDuration;


    // --- Composição (O Player "possui um" Element) ---
    // Usamos std::unique_ptr para gerenciar automaticamente a memória do Elemento.
    // O Player é "dono" do seu Elemento.
    std::unique_ptr<IElement> element;



public:

    /**
     * @brief Construtor que usa Injeção de Dependência (D de SOLID).
     * O Player não cria seu elemento; ele o recebe "pronto"
     * atráves de um ponteiro. Isso desacopla o Player do processo
     * de criação dos Elementos.
     * @param element Um ponteiro para o kit de Elementos que este jogador usará.
     */

     Player(std::unique_ptr<IElement> element);
    
     // --------- ações do combate --------------
     void takeDamage(int amount);
     void heal(int amount);
     bool useEnergy(int amount); //retorna true se tiver energia, false se não
     void applyStatus(std::string newStatus, int duration);

     //------------ atualizações de turno --------
     void updateStatusEffects();

    //------ getters(para o 'Game' e 'UI' lerem o estado) -------
    bool isAlive() const;
    int getHealth() const;
    int getEnergy() const;
    int getPower() const;
    int getArmor() const;
    int getSpeed() const;
    std::string getStatus() const;

    IElement* getElement() const; // -> permite ao 'Game' chamar habilidades


};

