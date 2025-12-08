# Fila de Prioridade – Show da Katy Perry

Projeto de estrutura de dados para simular a entrada de fãs em um show da Katy Perry, usando conceitos clássicos de ED:

•⁠  ⁠Fila simples (FIFO)
•⁠  ⁠Fila de prioridade
•⁠  ⁠Múltiplas filas por setor
•⁠  ⁠Lista de espera
•⁠  ⁠Histórico de atendidos
•⁠  ⁠Grafo de grupos/amizades
•⁠  ⁠Busca em Largura (BFS)

Alunos: Pedro Vilela Alves de Castro, Michel Delforge Siqueira, Diana Galdino e Maria Fernanda Luna.  

---

## Conceitos de Estrutura de Dados Utilizados

### 1. Fila (FIFO – First In, First Out)

No arquivo fila_exemplo.c é mostrado um exemplo de fila simples, onde:

•⁠  ⁠Quem chega primeiro, **sai primeiro.
•⁠  ⁠Usada apenas para ilustrar o comportamento básico de uma fila comum.

Esse exemplo serve como comparação para a fila de prioridade usada no sistema principal.

---

### 2. Fila de Prioridade

Arquivos principais: fila.h e fila.c.

•⁠  ⁠Cada fã tem uma prioridade numérica (maior = entra antes).
•⁠  ⁠As inserções garantem que a fila fique ordenada por prioridade.
•⁠  ⁠A remoção sempre ocorre no elemento de maior prioridade.

Aplicação no projeto:

•⁠  ⁠Setores do show com prioridades diferentes:
  - Camarote / VIP → maior prioridade  
  - Premium → prioridade intermediária  
  - Pista comum → menor prioridade  

---

### 3. Múltiplas Filas por Setor

No main.c, o sistema usa uma fila de prioridade para cada setor:

•⁠  ⁠Fila da Pista
•⁠  ⁠Fila Premium
•⁠  ⁠Fila de Camarote
•⁠  ⁠Fila de Espera (quando o local está cheio)
•⁠  ⁠Fila de Atendidos (histórico de quem já entrou)

Isso permite simular regras diferentes para cada setor e organizar melhor os fãs.

---

### 4. Limite de Capacidade + Lista de Espera

Também em main.c:

•⁠  ⁠O show possui um limite máximo de capacidade.
•⁠  ⁠Ao tentar adicionar um fã:
  - Se ainda há espaço, ele entra na fila do seu setor.
  - Se o limite é atingido, ele vai para a lista de espera.

Quando alguém entra no show e libera espaço, pessoas da lista de espera podem ser movidas para as filas principais.

---

### 5. Histórico de Atendidos

Recurso usado para registrar a ordem de entrada no show:

•⁠  ⁠Cada fã chamado é inserido na fila de atendidos.
•⁠  ⁠O sistema permite:
  - Listar o histórico completo (quem já entrou e em que ordem).
  - Consultar se um fã já entrou, procurando pelo nome no histórico.

Isso transforma o sistema em um controle real de entrada, não apenas de espera.

---

### 6. Grafo de Grupos / Amizades

Além das filas, o projeto usa um Grafo para representar grupos de pessoas:

•⁠  ⁠Cada vértice do grafo representa uma pessoa cadastrada.
•⁠  ⁠Uma aresta significa que duas pessoas são do mesmo grupo/turma (vieram juntas).

Integração com o cadastro:

•⁠  ⁠Ao inserir um fã, o sistema pergunta se ele faz parte de um grupo com alguém já cadastrado.
•⁠  ⁠Se sim, é criada uma ligação (aresta) entre essas duas pessoas no grafo.

---

### 7. Busca em Largura (BFS) no Grafo

O grafo permite duas operações principais no menu:

1.⁠ ⁠Ver grupo de uma pessoa (BFS)  
   - Dado o nome de uma pessoa, o sistema faz uma Busca em Largura no grafo.  
   - Imprime todas as pessoas conectadas a ela (o grupo inteiro).

2.⁠ ⁠Ver se duas pessoas são do mesmo grupo  
   - O usuário informa duas pessoas.  
   - A partir da primeira, o programa faz uma BFS para saber se é possível chegar até a segunda.  
   - Se houver caminho entre elas, elas pertencem ao mesmo grupo.

---

## Arquivos do Projeto

•⁠  ⁠fila.h – Declaração das operações de fila de prioridade.  
•⁠  ⁠fila.c – Implementação da fila de prioridade (inserção ordenada, remoção, impressão, consulta, etc.).  
•⁠  ⁠main.c – Sistema completo do show:
  - múltiplas filas por setor,  
  - limite de capacidade + lista de espera,  
  - histórico de atendidos,  
  - grafo de grupos e operações com BFS,  
  - menu interativo.  
•⁠  ⁠fila_exemplo.c – Exemplo de fila FIFO simples, apenas para comparação didática.

---

## Visão Geral do que o Sistema Faz

•⁠  ⁠Controla quem entra no show respeitando:
  - prioridade de setor,
  - capacidade máxima,
  - ordem de chegada dentro de cada prioridade.
•⁠  ⁠Mantém:
  - quem ainda está aguardando (filas por setor + espera),
  - quem já entrou (histórico),
  - quais pessoas fazem parte de grupos (grafo).
•⁠  ⁠Usa conceitos de:
  - Fila FIFO
  - Fila de Prioridade
  - Listas encadeadas
  - Grafo
  - Busca em Largura (BFS)  
  integrados em um único cenário prático: a organização da fila de um show.
