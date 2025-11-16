# Fatal Kombat 1v1

![Fatal Kombat Banner](docs/img/fatalkombat1v1.png)

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue.svg)
![Architecture](https://img.shields.io/badge/Architecture-OOP%20%7C%20SOLID-purple.svg)
![Platform](https://img.shields.io/badge/Platform-Console-lightgrey.svg)
![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)

`Fatal Kombat 1v1` é um jogo de luta 1v1 em turnos para console, desenvolvido em C++ moderno. O projeto foi arquitetado desde o início seguindo os princípios da **Programação Orientada a Objetos (POO)** e do design **SOLID**, garantindo um código modular, extensível e de fácil manutenção.

## 🌟 Funcionalidades

* **Sistema de Batalha em Turnos:** Escolha entre atacar, defender ou usar habilidades especiais que consomem energia.
* **14+ Elementos Únicos:** Jogue com classes como Fire, Water, Static, Holy, Venom, e até classes secretas como Idler/Tech, cada uma com 3 habilidades e 1 passiva.
* **Modo vs. IA:** Teste suas habilidades contra uma IA com lógicas customizadas para cada Elemento.
* **Modo vs. Jogador:** Jogue localmente contra um amigo (hot-seat).
* **Persistência de Dados:** O jogo salva o histórico de vitórias/derrotas de cada confronto em um arquivo (`Balance.txt`) para análise de balanceamento.
* **Mecânicas de Jogo Profundas:** Inclui gerenciamento de energia, efeitos de status (Stun, Burn, Poison, etc.), e passivas únicas.

---

## 🛠️ Arquitetura e Design

Este projeto foi construído com uma ênfase principal em código limpo e design robusto. A arquitetura segue os 5 princípios SOLID para criar um sistema desacoplado e coeso.

* **[S] Princípio da Responsabilidade Única:** Cada classe tem uma, e apenas uma, razão para mudar.
    * `Player`: Gerencia o estado de um jogador (vida, energia, status).
    * `Element`: Define os atributos e habilidades de um personagem.
    * `GameLoop`: Orquestra os turnos e o estado do jogo.
    * `UIManager`: Responsável por toda a renderização no console.

* **[O] Princípio Aberto/Fechado:** O sistema é **aberto para extensão**, mas fechado para modificação.
    * Para adicionar um novo "Elemento" (personagem), basta criar uma nova classe que herde da interface `IElement`. O núcleo do sistema de combate não precisa ser alterado.

* **[L] Princípio da Substituição de Liskov:** A lógica do jogo opera através de interfaces (ex: `IElement`), permitindo que qualquer classe de elemento concreta (`FireElement`, `WaterElement`) seja usada sem quebrar o sistema.

* **[I] Princípio da Segregação de Interface:** As interfaces são pequenas e específicas (ex: `IAttack`, `IDefend`), garantindo que as classes não dependam de métodos que não utilizam.

* **[D] Princípio da Inversão de Dependência:** Módulos de alto nível (como `GameLoop`) dependem de abstrações (interfaces), não de implementações de baixo nível (como `ConsoleRenderer` ou `FileLogger`). Isso torna o código testável e modular.


---

## 🚀 Como Compilar e Executar

O projeto é dividido em múltiplos arquivos (`.h` e `.cpp`), organizados em pastas `include/` e `src/`.

### 1. Pré-requisitos

Você precisa de um compilador C++ moderno (g++, MSVC, Clang) que suporte C++17 ou superior.

### 2. Compilação (Recomendado: CMake ou Makefile)

Para um projeto com múltiplos arquivos, é altamente recomendado usar um sistema de build.

**Usando g++ (Exemplo Simples):**

Se você preferir compilar manualmente, pode usar um comando como este na raiz do projeto:

```sh
# Compila todos os arquivos .cpp da pasta 'src'
# Adiciona a pasta 'include' ao caminho de busca dos headers
# Gera o executável 'fatalkombat'
g++ src/*.cpp -Iinclude -o fatalkombat -std=c++17

```

### 3. Execução

Após a compilação, execute o arquivo gerado:

```bash
# No Linux / macOS
./fatalkombat

# No Windows
.\fatalkombat.exe

```
---

## 🎮 Como Jogar

1. **Inicie o jogo.**
2. **Siga as instruções no menu principal** (Pressione Start).
3. **Seleção de Personagem:** Ambos os jogadores (ou o jogador e a IA) escolhem seus Elementos. Uma descrição de cada habilidade será mostrada.
4. **Batalha:** Em cada turno, você verá um menu de ações:
    - `(1) Attack`: Um ataque básico que usa seu stat power.
    - `(2) Guard`: Reduz o dano recebido no próximo ataque inimigo.
    - `(3) Habilidade 1`: Habilidade de baixo custo de energia.
    - `(4) Habilidade 2`: Habilidade de médio custo/utilidade.
    - `(5) Habilidade 3`: Habilidade "Ultimate" de alto custo.
    - `(6) Surrender`: Desistir da partida.
5. **Vence o jogador** que reduzir a vida do oponente a 0.
6. **Após a partida,** o resultado é salvo e você pode optar por ver as estatísticas de confrontos de todos os Elementos.

---

## 📄 Licença

Este projeto é distribuído sob a licença MIT. Veja o arquivo [LICENSE](LICENSE) para mais detalhes.