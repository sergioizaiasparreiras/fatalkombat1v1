# Documentação da Arquitetura: Fatal Kombat 1v1

Este documento é um mergulho técnico na arquitetura de software do projeto `Fatal Kombat 1v1`. Ele serve como um guia para desenvolvedores entenderem o design do código, o fluxo de dados e como os princípios SOLID foram aplicados.

O projeto é construído em C++ moderno, seguindo um padrão de **Arquitetura em 3 Camadas** desacopladas, o que permite alta manutenibilidade e extensibilidade.

---

## 1. O Diagrama UML 

A imagem abaixo é a "planta" de toda a nossa arquitetura. Cada caixa, linha e seta foi escolhida para reforçar os princípios de design de código limpo.

![diagramaUML](img/fatalkombat1v1UML.jpg)

---

## 2. A Filosofia das 3 Camadas

A arquitetura é dividida em três camadas lógicas que se comunicam de cima para baixo.

### 🏛️ Camada 1: As Interfaces 

Esta é a camada mais alta e mais importante. Ela define o **"O Quê"** o nosso sistema faz, sem se importar com o "Como". Ela é composta por classes puramente abstratas (interfaces).

* **`IElement`**: O contrato que *todo* personagem (Elemento) deve assinar. Garante que todo Elemento terá stats base, 3 habilidades e uma lógica de IA.
* **`IUIManager`**: O contrato para *toda* interface de usuário. Garante que o sistema pode exibir menus, obter ações e mostrar o estado do jogo.
* **`IStatsManager`**: O contrato para *todo* sistema de estatísticas. Garante que o sistema pode gravar e ler resultados de partidas.

**Princípio Aplicado:** **(D) Inversão de Dependência**. A lógica do nosso jogo (Camada 2) não dependerá de `ConsoleUIManager` ou `FireElement` (Camada 3). Ela dependerá *apenas* dessas abstrações.

### 🧠 Camada 2: A Lógica Central 

Esta camada orquestra o fluxo do jogo e gerencia o estado. Ela é o **"Quando"** as coisas acontecem. Ela não sabe *como* imprimir na tela ou *como* uma habilidade funciona; ela apenas delega essas tarefas para as interfaces da Camada 1.

* **`Game`**: O "Maestro" do jogo. Ele gerencia o loop principal (`run()`), os turnos (`performTurn()`) e a inicialização. É o único que sabe que o jogo existe.
* **`Player`**: Uma classe de "Estado". Sua única responsabilidade é guardar a vida, energia, status e o "kit de habilidades" (`IElement`) de um jogador.

**Princípio Aplicado:** **(S) Responsabilidade Única**. A `Game` cuida do *fluxo*. O `Player` cuida do *estado*. Cada um tem um único (e claro) trabalho.

### 🔌 Camada 3: As Implementações 

Esta camada é o "chão de fábrica". Ela define o **"Como"** as tarefas são executadas. São as classes concretas que "assinam os contratos" da Camada 1 e fazem o trabalho sujo.

* **`FireElement`, `WaterElement`, etc.**: Implementam o `IElement`. É aqui que a lógica do `castAbility1()` (ex: `target->takeDamage(40)`) realmente vive.
* **`ConsoleUIManager`**: Implementa o `IUIManager`. É aqui que as chamadas `std::cout` e `std::cin` existem.
* **`FileStatsManager`**: Implementa o `IStatsManager`. É aqui que o `Balance.txt` é lido e escrito usando `fstream`.

**Princípio Aplicado:** **(O) Aberto/Fechado**. Se quisermos adicionar um `EarthElement`, apenas criamos `EarthElement.h/.cpp` nesta camada. O `Game` e o `Player` (Camada 2) não precisam ser modificados. O sistema está "aberto para extensão" sem estar "aberto para modificação".

---

## 3. Entendendo as Relações do Diagrama

Cada linha no diagrama tem um significado preciso que define como as classes se comunicam.

### Generalização (Herança)
* **Seta:** `---|> ` (Linha sólida com triângulo vazio)
* **Exemplos:** `FireElement --|> IElement`, `ConsoleUIManager --|> IUIManager`
* **O que significa:** A relação "É UM". `FireElement` *é um* `IElement`. `ConsoleUIManager` *é um* `IUIManager`. A classe filha (concreta) está prometendo implementar todos os métodos abstratos da classe mãe (interface).

### Composição
* **Seta:** `*----` (Linha sólida com losango **preenchido**)
* **Exemplo:** `Player *---- IElement`
* **O que significa:** A relação "É DONO DE". O `Player` *é dono* de um `IElement` e é responsável por seu ciclo de vida. Se o `Player` for destruído, o `IElement` é destruído junto. Em C++, isso representa semanticamente um `std::unique_ptr<IElement>` dentro da classe `Player`.

### Agregação
* **Seta:** `o----` (Linha sólida com losango **vazio**)
* **Exemplos:** `Game o---- IUIManager`, `Game o---- IStatsManager`, `Game o---- Player`
* **O que significa:** A relação "USA UM" (ou "tem um" fraco). O `Game` *usa* uma `IUIManager`, mas não é o "dono" dela. Ela é "injetada" (passada) para o `Game`. Se o `Game` for destruído, a `IUIManager` e os `Player` (que foram criados fora) ainda podem existir. Em C++, isso representa um ponteiro bruto (`Player*`, `IUIManager*`).

### Dependência
* **Seta:** `..>` (Linha tracejada com seta aberta - *Nota: esta seta falta no seu diagrama atual, mas é necessária para completar*)
* **Exemplos (deve adicionar):** `FireElement ..> Player`, `FileStatsManager ..> IElement`
* **O que significa:** A relação "CONHECE UM". É a mais fraca. O `FireElement` "conhece" o `Player` apenas porque o recebe como parâmetro de método (`castAbility(Player& target)`), mas não o armazena.

---

## 4. Fluxo de Um Turno 

Para ver como tudo funciona junto, veja o fluxo de comando para um único ataque:

1.  A classe `Game` está no loop `run()`. Ela chama `ui->getPlayerAction(currentPlayer)`.
2.  O `Game` não sabe o que isso faz. Ele só espera por um `int`.
3.  A implementação `ConsoleUIManager` recebe a chamada. Ela imprime o menu no console (`std::cout`) e espera o usuário digitar (`std::cin`). O usuário digita "3" (Habilidade 1).
4.  O `ConsoleUIManager` retorna `3` para a `Game`.
5.  O `Game` (baseado na ação "3") chama `currentPlayer->getElement()->castAbility1(*currentPlayer, *enemyPlayer)`.
6.  O `Game` não sabe qual habilidade é essa. Ele só delega.
7.  O `currentPlayer` (que é um `FireElement`) recebe a chamada. Seu método `castAbility1()` é executado.
8.  O `FireElement` então chama `target->takeDamage(40)`.
9.  O `Game` então chama `ui->displayGameState(player1, player2)` para mostrar a vida atualizada.

**Conclusão do Fluxo:** O `Game` (Camada 2) atua como um "maestro", dizendo às interfaces (Camada 1) *o que* fazer, e as implementações (Camada 3) executam *como* fazer, sem que as camadas se misturem.