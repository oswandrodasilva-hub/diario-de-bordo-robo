# Diário de Bordo do Robô — Manipulação de Arquivos em C

Programa em C que registra os testes de bancada de um gerador
(Testes A, B, C e D) num arquivo CSV e lê os registros de volta.

## O que ele faz
- Registra um teste (tipo, tensão, corrente) e calcula P = V × I
- Acrescenta no arquivo sem apagar os anteriores (modo "a")
- Lista os testes gravados, a potência média e a maior potência

## Conceitos usados
- fopen com verificação de NULL; modos "a" e "r"
- fprintf para escrever, fgets para ler linha a linha (EOF = NULL)
- Arrays paralelos para guardar os dados lidos
- fclose para garantir a gravação

## Como compilar e rodar
gcc -Wall -o diario_bordo_robo diario_bordo_robo.c
./diario_bordo_robo

## Exemplo
testes_gerador_exemplo.csv traz 3 registros de exemplo (valores
fictícios, só para mostrar o formato): média 7,67 W, maior 13,00 W.

## Próximos desafios
- Mostrar só os testes de um tipo (ex.: só o tipo C)
- Calcular o rendimento (saída ÷ entrada) quando houver potência
  de entrada registrada

---

**Oswandro Simões da Silva** — estudante de Ciências e Engenharia
da Computação (Unicid/Cruzeiro do Sul), técnico em eletrônica.
Portfólio: https://www.linkedin.com/in/oswandro-simões-da-silva-1657423b9
