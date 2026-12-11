# 🤖 Robô Sumô EXÓDIA

Robô de sumô autônomo com Arduino, desenvolvido pela equipe **ENGCOMPERS** (Engenharia da Computação, UVV).

## 🏆 Resultados

- 🥇 **1º lugar no Sumô Tech Fight 2026**, na Universidade Vila Velha (UVV), entre 59 equipes
- 🥈 **2º lugar na Inova Week**, entre 71 equipes

**Equipe:** Matheus Schmidt (líder), Fellipe Gabriel, Renan Nunes, Mateus Zóboli e Lemuel Garcia
**Orientação:** Prof. Abrantes Araújo Silva Filho

Fellipe foi responsável pelo hardware do robô: montagem, ligação dos sensores e controle dos motores.

## 🔧 Hardware

| Componente | Função |
|---|---|
| Arduino | Controle principal |
| Driver TB6612FNG | Ponte H dupla para os dois motores (PWM e direção) |
| 2× HC-SR04 (esquerda e direita) | Detecção do adversário por ultrassom |
| 2× QRE (esquerda e direita) | Detecção da borda branca da arena |
| Botão e buzzer | Início da luta com contagem regressiva de 5 s |

Na Inova Week, a equipe adicionou um sensor para iniciar o robô por controle remoto em vez do botão.

### Pinagem (versão final)

| Sinal | Pino |
|---|---|
| Motor A: AIN1, AIN2, PWMA | 4, 5, 3 |
| Motor B: BIN1, BIN2, PWMB | 7, 8, 6 |
| STBY (driver) | 9 |
| HC-SR04 esquerdo: TRIG, ECHO | 10, 11 |
| HC-SR04 direito: TRIG, ECHO | 12, 13 |
| QRE esquerdo e direito | A0, A1 |
| Botão / Buzzer | 2 / A2 |

## 🧠 Estratégia (versão final)

A cada ciclo do loop, o robô segue esta ordem de prioridade:

1. **Borda:** se algum QRE detecta a borda branca, o robô dá ré e gira para o lado oposto.
2. **Ataque:** se algum ultrassom detecta o adversário a até 35 cm, o robô avança em velocidade máxima.
3. **Busca (spin search):** se não encontra nada, o robô gira no próprio eixo procurando o adversário.

Velocidades, distância de ataque, limites dos sensores e tempos de manobra ficam em variáveis no topo do código, para calibrar rápido na arena.

## 📁 Estrutura

```
versao-final/exodia/     → código usado na competição (TB6612FNG + 2 HC-SR04 + 2 QRE)
evolucao/                → versões anteriores com shield AFMotor, guardadas como histórico
  hunter-mode/           → modo caçador
  best-strategy/
  beter-strategy/
  spin-search-afmotor/
```

## ▶️ Como usar

1. Abra `versao-final/exodia/exodia.ino` na Arduino IDE.
2. Calibre `limiteBrancoEsq` e `limiteBrancoDir` com os valores lidos no Monitor Serial (9600 baud).
3. Envie o código para a placa, posicione o robô e aperte o botão: após 5 bipes, ele começa a lutar.

---

Este repositório reúne o código que antes estava em [code](https://github.com/Fellipeg7/code), [EngCompers](https://github.com/Fellipeg7/EngCompers) e [Code-Spin-Search](https://github.com/Fellipeg7/Code-Spin-Search).
