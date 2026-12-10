# Bayes Tree

**Disciplina:** Estrutura de Dados I (2026.2)\
**Nome:** Thamyle Cendon Silva\
**Matrícula:** 20250114138\
**Algoritmo escolhido:** Algoritmo de Kruskal\
**Vídeo da apresentação:** [[link do vídeo](https://drive.google.com/file/d/15i3ch2o3-oE7995CagHOBAjioE50ooQt/view?usp=sharing)]

OBS.: O vídeo possui 16 minutos, mas o principal foi mostrado com 11 minutos.

O repositório traz duas implementações em C que usam Kruskal com Union-Find.

| Implementação | Entrada | Resultado |
|---|---|---|
| [Bayes Tree](#bayes-tree--chowliu) | CSV de observações e dicionário de estados | Árvore geradora **máxima**, com a informação mútua como peso |
| [Example](#example--kruskal-passo-a-passo) | Grafo com pesos fornecidos em `entrada.txt` | Árvore geradora **mínima**, com as decisões exibidas passo a passo |

## Bayes Tree — Chow–Liu

### Sobre o projeto

O monitoramento em Unidades de Terapia Intensiva (UTI) exige a interpretação rápida e integrada de parâmetros fisiológicos inter-relacionados. Modelos de aprendizado profundo podem ter bom desempenho preditivo, mas sua baixa transparência pode dificultar a auditoria de como as variáveis contribuíram para uma estimativa. As redes Bayesianas oferecem uma representação explícita dessas relações: em um grafo acíclico direcionado (DAG), os nós representam variáveis e a estrutura descreve como suas dependências probabilísticas são organizadas.

Aprender uma estrutura ótima diretamente dos dados é um problema NP-difícil para formulações gerais de redes Bayesianas. Em 1968, Chow e Liu mostraram que, ao restringir o problema à classe das árvores de dependência, a aproximação que minimiza a divergência de Kullback–Leibler em relação à distribuição conjunta pode ser encontrada por meio de uma **árvore geradora máxima**, usando a informação mútua como peso das arestas.

O **Bayes Tree** implementa essa abordagem em C. Seu intuito é demonstrar como **Kruskal e Union-Find** podem ser usados para aprender uma estrutura probabilística a partir de dados, selecionando conexões que preservam o máximo de informação mútua dentro do limite de uma árvore. No benchmark ALARM, o programa usa 5.000 observações simuladas para calcular os pesos dos 666 pares possíveis entre 37 variáveis e selecionar as 36 arestas da árvore.

**Kruskal** examina as arestas em ordem decrescente de peso. A estrutura **Union-Find**, com compressão de caminho e união por rank, indica se os extremos de cada aresta já pertencem ao mesmo componente. Se pertencerem a componentes diferentes, o programa aceita a aresta e une os grupos. Assim, a árvore conecta todas as variáveis sem formar ciclos.

Por fim, uma **busca em largura (BFS)** orienta a árvore a partir da raiz escolhida, definindo as relações pai–filho usadas na estimação das probabilidades condicionais.

### Como compilar

É necessário um compilador compatível com C11 e o `make`. Na raiz do projeto, execute:

```sh
make
```

O executável será criado em `build/bayes_tree`. Para rodar os testes:

```sh
make test
```

### Como executar

```sh
./build/bayes_tree <amostra.csv> <dicionario.csv> [--root <variavel>] [--export]
```

- `amostra.csv` contém as observações.
- `dicionario.csv` define os estados válidos de cada variável.
- `--root <variavel>` escolhe a raiz pelo nome exato da variável. Por padrão, o programa usa a primeira variável do dicionário.
- `--export` gera ou substitui `web/dados_rede.js`. Execute essa opção a partir da raiz do projeto.

### Formato da entrada

O programa recebe dois arquivos CSV separados por vírgulas.

**Amostra.** A primeira linha contém os nomes das variáveis. Cada linha seguinte representa uma observação, com um estado por variável. Os nomes das colunas devem corresponder aos nomes no dicionário. A ordem das colunas pode ser diferente.

Exemplo:

```csv
A,B,C,D
0,0,low,low
0,0,medium,medium
0,0,high,high
1,1,low,low
1,1,medium,medium
1,1,high,high
```

**Dicionário.** Use o cabeçalho `variable_id,variable,state_id,state`. Cada linha declara um estado. Agrupe os estados da mesma variável em linhas consecutivas e numere os identificadores de variáveis e de estados a partir de zero. Um estado declarado pode estar ausente da amostra.

Exemplo para a variável `A`:

```csv
variable_id,variable,state_id,state
0,A,0,0
0,A,1,1
```

Para executar a amostra acima, use o dicionário completo de `tests/fixtures/small_states.csv`. A implementação aceita até **5.000 observações**, **64 variáveis** e **4 estados por variável**.

### Execução com a amostra pequena

```sh
./build/bayes_tree tests/fixtures/small.csv tests/fixtures/small_states.csv --root A
```

Trecho esperado da saída:

```text
Loaded 6 records and 4 variables.
Selected root: A
Directed Chow-Liu tree (3 edges):
  A -> B (MI = 0.278072)
  A -> C (MI = 0.000000)
  C -> D (MI = 0.214012)
Tree weight (sum of edge MI): 0.492084 bits
```

Em seguida, o programa imprime a tabela de probabilidades. Nesse exemplo, `P(A=0) = 0.500000` e `P(B=0 | A=0) = 0.800000`. Ao executar com `--root C`, a aresta entre `A` e `C` inverte de direção e o peso total permanece igual.

### Complexidade

Para `N` observações e `V` variáveis, o cálculo da informação mútua percorre os dados para cada um dos `V(V-1)/2` pares. Com até quatro estados por variável, essa etapa custa `O(NV²)`.

Kruskal ordena as `E = V(V-1)/2` arestas candidatas e usa Union-Find com compressão de caminho e união por rank para controlar os componentes. Considerando uma ordenação em `O(E log E)`, a etapa de Kruskal custa `O(V² log V)`. A BFS percorre a árvore selecionada e orienta as `V-1` arestas em `O(V)`.


## Example — Kruskal passo a passo

O [exemplo didático](example/) recebe um grafo não direcionado com pesos definidos na entrada. Kruskal percorre as arestas em ordem crescente e usa Union-Find com compressão de caminho para detectar ciclos. Quando os extremos têm representantes diferentes, a aresta entra na árvore e os componentes são unidos.

### Como executar

Na raiz do repositório, execute:

```sh
make -B -C example
```

O comando compila o programa, executa a amostra padrão e grava `example/dados.js`. Abra ou recarregue [example/index.html](example/index.html) no navegador. Use **Próxima aresta** e **Voltar** para percorrer as decisões.

### Entrada da demonstração

A primeira linha de [entrada.txt](example/entrada.txt) informa o número de vértices e arestas. Cada linha seguinte contém dois vértices e o peso inteiro da ligação. Por exemplo, `A H 4` liga A a H com peso 4. Para experimentar outro grafo, altere a entrada e execute o comando novamente.

```text
8 16
C F 22
A B 10
E H 37
B D 15
A H 4
F H 26
A C 12
B H 9
D E 35
C G 20
B G 24
A F 42
D H 11
C E 18
F G 19
A E 33
```

Na amostra atual, o grafo tem **8 vértices e 16 arestas**. Kruskal aceita A–H e B–H e rejeita A–B porque ela fecharia o ciclo A–H–B–A. Ao final, foram examinadas **9 arestas**, das quais **7 foram aceitas** e **2 rejeitadas**. O peso total da árvore é **93**.

### Custo do algoritmo

Sejam `V` o número de vértices e `E` o número de arestas. Na função [`kruskal`](example/kruskal.c), o custo vem de três etapas.

| Etapa | Custo de tempo | Origem no código |
|---|---|---|
| Inicializar os conjuntos | `O(V)` | O laço atribui `pai[i] = i` para cada vértice. |
| Ordenar as arestas | `O(E log E)`, assumindo uma ordenação com esse custo | A chamada a `qsort` ordena todas as arestas pelo peso. |
| Selecionar as arestas | `O(EV)` como limite superior simples | O laço examina até `E` arestas. Cada passo faz duas buscas de raiz, cada uma capaz de percorrer até `V - 1` ponteiros. Quando a aresta é aceita, a união é uma atribuição. |

O limite superior da implementação é `O(V + E log E + EV)`, sob a hipótese de ordenação acima. A compressão de caminho encurta buscas futuras. Na amostra, o programa ordena as 16 arestas e examina 9 até selecionar as 7 necessárias.

### Arquivos principais

- [kruskal.c](example/kruskal.c) implementa a seleção das arestas e as operações de Union-Find.
- [main.c](example/main.c) lê a entrada, executa o algoritmo e escreve as decisões que alimentam a página.
- [index.html](example/index.html) e [demo.js](example/demo.js) mostram o grafo e o histórico de decisões.
