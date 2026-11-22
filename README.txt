# WordFrequency

Aplicação de linha de comando desenvolvida em **C++** para contagem e análise da frequência de palavras em arquivos `.txt`.

O projeto tem como objetivo comparar o desempenho e o comportamento interno de quatro estruturas de dados utilizadas como dicionários:

- **AVL Tree**
- **Red-Black Tree**
- **Hash Table com Encadeamento Exterior (Separate Chaining)**
- **Hash Table com Endereçamento Aberto (Open Addressing)**

A aplicação oferece suporte à acentuação, normalização de palavras e ordenação lexicográfica utilizando a biblioteca **Boost.Locale**.

---

## Sumário

- [Visão Geral](#visão-geral)
- [Tecnologias e Bibliotecas](#tecnologias-e-bibliotecas)
- [Estruturas de Dados](#estruturas-de-dados)
  - [Interface Base — dictionary](#interface-base--dictionary)
  - [Hash Table com Encadeamento Exterior — DictHTC](#1-hash-table-com-encadeamento-exterior--dicthtc)
  - [Hash Table com Endereçamento Aberto — DictHTO](#2-hash-table-com-endereçamento-aberto--dictho)
  - [Árvore AVL — dictAVL](#3-árvore-avl--dictavl)
  - [Árvore Red-Black — dictRB](#4-árvore-red-black--dictrb)
  - [Função de Hash FNV-1a](#função-de-hash-fnv-1a)
- [Fluxo de Funcionamento](#fluxo-de-funcionamento)
- [Arquitetura do Projeto](#arquitetura-do-projeto)
- [Pré-requisitos](#pré-requisitos)
- [Instalação e Compilação](#instalação-e-compilação)
- [Como Utilizar](#como-utilizar)
- [Saída Gerada](#saída-gerada)
- [Autores](#autores)

---

## Visão Geral

O WordFrequency foi desenvolvido para analisar a frequência de palavras em documentos de texto e permitir a comparação prática entre diferentes estruturas de dados.

Cada estrutura implementada possui características próprias de organização, inserção, busca, remoção e balanceamento. Durante a execução, a aplicação coleta métricas internas que permitem avaliar não apenas o tempo de processamento, mas também o comportamento de cada implementação.

### Principais funcionalidades

- Leitura de arquivos `.txt`.
- Identificação e normalização de palavras.
- Suporte a caracteres acentuados.
- Contagem de frequência de palavras.
- Comparação entre quatro estruturas de dados.
- Medição do tempo de execução.
- Contabilização de rotações, colisões e rehashes.
- Ordenação lexicográfica com suporte a acentuação.
- Exportação dos resultados para arquivos `.csv`.

---

## Tecnologias e Bibliotecas

| Tecnologia | Aplicação |
|---|---|
| **C++17 ou superior** | Linguagem principal do projeto |
| **Boost.Locale** | Normalização e comparação de palavras com suporte a acentuação |
| **STL** | Estruturas auxiliares e algoritmos da biblioteca padrão |
| **std::regex** | Validação dos tokens |
| **std::chrono** | Medição do tempo de execução |
| **g++ / clang++** | Compilação do projeto |

### Boost.Locale

A biblioteca Boost.Locale desempenha um papel importante no tratamento de palavras em português e outros idiomas que utilizam caracteres especiais.

São utilizados principalmente:

- `boost::locale::generator`: configuração do locale.
- `boost::locale::to_lower`: conversão de palavras para letras minúsculas.
- `boost::locale::collator`: comparação e ordenação lexicográfica considerando as regras linguísticas do locale.

---

## Estruturas de Dados

O projeto implementa quatro estruturas diferentes seguindo uma interface comum, permitindo que todas sejam utilizadas pelo mesmo fluxo de processamento.

### Interface Base — `dictionary`

**Arquivo:** `structure/dictionary.h`

A interface `dictionary<K, V>` estabelece o contrato utilizado pelas implementações.

Ela define os seguintes métodos:

| Método | Responsabilidade |
|---|---|
| `create` | Inicialização da estrutura |
| `get` | Recuperação de um valor |
| `length` | Retorno da quantidade de elementos |
| `update` | Atualização de um elemento |
| `contains` | Verificação da existência de uma chave |
| `insert` | Inserção de um novo elemento |
| `remove` | Remoção de um elemento |
| `clear` | Limpeza da estrutura |

Essa abordagem permite utilizar diferentes implementações sem modificar a lógica principal da aplicação.

---

### 1. Hash Table com Encadeamento Exterior — `DictHTC`

**Arquivos:**
- `structure/hashtables/dictHTC.h`
- `structure/hashtables/dictHTC.tpp`

**Implementação:**

- Utiliza um vetor de listas duplamente encadeadas:
  `std::vector<std::list<std::pair<Key, Value>>>`.
- Inicialização com tamanho primo de 13 posições.
- Fator de carga máximo padrão de `0.7`.
- Tratamento de colisões por encadeamento exterior (*Separate Chaining*).
- Expansão dinâmica por meio de `rehash`.
- Redução da tabela quando o fator de ocupação fica abaixo de `0.2`.
- Iterador próprio para percorrer os elementos armazenados.

**Métricas coletadas:**

- `get_rehashes_counter()`: quantidade de redimensionamentos.
- `get_collision_counter()`: quantidade de colisões registradas.

---

### 2. Hash Table com Endereçamento Aberto — `DictHTO`

**Arquivos:**
- `structure/hashtables/dictHTO.h`
- `structure/hashtables/dictHTO.tpp`

**Implementação:**

- Utiliza um vetor contíguo de estruturas `Bucket<Key, Value>`.
- Cada posição possui um dos seguintes estados:
  - `EMPTY`: posição nunca utilizada.
  - `ACTIVE`: posição ocupada.
  - `DELETED`: posição removida (*tombstone*).
- Inicialização com tamanho primo de 13 posições.
- Fator de carga máximo padrão de `0.4`.
- Tratamento de colisões por *Double Hashing*.
- Redimensionamento dinâmico com suporte a expansão e redução.

**Função de dispersão:**

A resolução de colisões utiliza duas funções de hash:

\[
h(k,i) = (h_1(k) + i \cdot h_2(k)) \bmod M
\]

Onde:

\[
h_1(k) = FNV1A(k) \bmod M
\]

\[
h_2(k) = 1 + (FNV1A(k) \bmod (M-1))
\]

Sendo `M` o tamanho atual da tabela.

**Métricas coletadas:**

- `get_rehashing_counter()`: quantidade de redimensionamentos.
- `get_collision_counter()`: quantidade de colisões registradas.

---

### 3. Árvore AVL — `dictAVL`

**Arquivos:**
- `structure/trees/dictAVL.h`
- `structure/trees/dictAVL.tpp`
- `structure/trees/comparator.h`

**Implementação:**

A árvore AVL é uma árvore binária de busca autobalanceada que mantém o equilíbrio de seus nós por meio de rotações.

Cada nó `NodeAVL<K, V>` armazena:

- Chave e valor.
- Altura do nó (`height`).
- Ponteiro para o filho esquerdo (`left`).
- Ponteiro para o filho direito (`right`).

O balanceamento é realizado após inserções e remoções, recalculando as alturas e verificando o fator de balanceamento:

\[
FB = h_{\text{esquerda}} - h_{\text{direita}}
\]

Quando o valor absoluto do fator de balanceamento ultrapassa 1, são executadas rotações simples ou duplas.

**Rotações utilizadas:**

- `rotateLeft`
- `rotateRight`

**Características adicionais:**

- Contabilização de rotações por meio de `getRotacoes()`.
- Iterador *in-order* implementado de forma iterativa.
- Utilização de `std::stack` para percorrer os elementos em ordem crescente de chave.

---

### 4. Árvore Red-Black — `dictRB`

**Arquivos:**
- `structure/trees/dictRB.h`
- `structure/trees/dictRB.tpp`
- `structure/trees/comparator.h`

**Implementação:**

A Red-Black é uma árvore binária de busca autobalanceada que utiliza propriedades de coloração para manter sua altura controlada.

Cada nó `NodeRB<K, V>` armazena:

- Chave e valor.
- Cor (`RED` ou `BLACK`).
- Ponteiros para os nós filhos.
- Ponteiro para o nó pai (`parent`).

O balanceamento é realizado por meio de recolorações e rotações, mantendo as propriedades fundamentais da estrutura.

**Métodos de balanceamento:**

- `fixInsert`: restaura as propriedades após inserções.
- `fixRemove`: restaura as propriedades após remoções.
- `rotateLeft` e `rotateRight`: realizam as rotações necessárias.

**Características adicionais:**

- Contabilização de rotações por meio de `getRotacoes()`.
- Iterador *in-order* iterativo utilizando `std::stack`.
- Percurso dos elementos em ordem crescente de chave.

---

### Função de Hash FNV-1a

**Arquivo:** `structure/hashtables/fnv1a.h`

O projeto utiliza o algoritmo **FNV-1a de 64 bits** como função de dispersão nas tabelas hash.

Constantes utilizadas:

| Constante | Valor |
|---|---|
| `OFFSET_BASIS` | `14695981039346656037ULL` |
| `PRIME` | `1099511628211ULL` |

A implementação possui sobrecargas de `operator()` para trabalhar com:

- `std::string`
- `const char*`
- Tipos primitivos genéricos

---

## Fluxo de Funcionamento

O processamento de um arquivo ocorre em três etapas principais.

### 1. Leitura, Tokenização e Normalização

**Responsável:** `Reader`

1. Abre o arquivo `.txt` e realiza a leitura linha por linha.
2. Separa os tokens utilizando `std::stringstream`.
3. Remove aspas tipográficas e pontuações ASCII das extremidades.
4. Valida os tokens utilizando expressões regulares (`std::regex`).
5. Aceita palavras com caracteres acentuados e palavras compostas ligadas por hífen.
6. Converte as palavras válidas para letras minúsculas utilizando `boost::locale::to_lower`.

### 2. Contagem de Frequência e Coleta de Métricas

**Responsável:** `dictionary<K, V>`

Cada palavra identificada é inserida na estrutura selecionada. Caso já exista, sua frequência é incrementada.

Durante esse processo, são coletadas as seguintes informações:

| Métrica | Árvores | Tabelas Hash |
|---|---|---|
| Tempo de execução | Sim | Sim |
| Comparações | Sim | Sim |
| Rotações | Sim | Não |
| Colisões | Não | Sim |
| Rehashes | Não | Sim |

O tempo de processamento é medido utilizando `std::chrono::high_resolution_clock`, com resultado apresentado em milissegundos.

### 3. Ordenação e Exportação

**Responsável:** `Writer`

Após a contagem:

- Nas árvores AVL e Red-Black, os elementos são percorridos em ordem lexicográfica por meio de iteradores *in-order*.
- Nas tabelas hash, os elementos ativos são extraídos e ordenados com `std::sort`.
- A ordenação utiliza o comparador `LocaleComparator`, baseado no *collator* primário do Boost.Locale.
- O resultado final é exportado para um arquivo `.csv`.

---

## Arquitetura do Projeto

A organização dos arquivos segue uma separação de responsabilidades entre leitura, estruturas de dados, processamento e escrita.

```text
WordFrequency/
│
├── main.cpp
├── README.txt
├── .gitignore
│
├── reader/
│   ├── reader.h
│   └── reader.tpp
│
├── structure/
│   ├── dictionary.h
│   │
│   ├── hashtables/
│   │   ├── fnv1a.h
│   │   ├── dictHTC.h
│   │   ├── dictHTC.tpp
│   │   ├── dictHTO.h
│   │   └── dictHTO.tpp
│   │
│   └── trees/
│       ├── comparator.h
│       ├── dictAVL.h
│       ├── dictAVL.tpp
│       ├── dictRB.h
│       └── dictRB.tpp
│
└── writer/
    ├── writer.h
    └── writer.tpp
```

### Responsabilidades dos diretórios

| Diretório/Arquivo | Responsabilidade |
|---|---|
| `main.cpp` | Interface CLI e fluxo principal da aplicação |
| `reader/` | Leitura, tokenização e normalização |
| `structure/` | Interface e implementações das estruturas de dados |
| `hashtables/` | Tabelas hash e função FNV-1a |
| `trees/` | Árvores AVL, Red-Black e comparadores |
| `writer/` | Formatação e exportação dos resultados |

---

## Pré-requisitos

Para compilar e executar o projeto, é necessário possuir:

- Compilador compatível com C++17 ou superior.
- Biblioteca Boost.Locale instalada.
- Ferramenta de compilação `g++` ou `clang++`.
- Sistema operacional compatível com as dependências utilizadas.

### Instalação das dependências no Ubuntu

```bash
sudo apt update
sudo apt install build-essential libboost-locale-dev
```

---

## Instalação e Compilação

Clone o repositório:

```bash
git clone <URL_DO_REPOSITORIO>
```

Acesse o diretório:

```bash
cd WordFrequency
```

Compile o projeto utilizando o compilador C++ e vinculando a biblioteca Boost.Locale.

```bash
g++ -std=c++17 main.cpp -o WordFrequency -lboost_locale
```

> **Observação:** caso o projeto utilize outros arquivos `.cpp`, eles também deverão ser incluídos no comando de compilação. Os arquivos `.tpp` são implementações de templates e devem estar disponíveis por meio dos respectivos cabeçalhos.

---

## Como Utilizar

A aplicação funciona por meio de argumentos de linha de comando.

Selecione a estrutura desejada e informe o arquivo de texto que será analisado.

### Estruturas disponíveis

| Argumento | Estrutura |
|---|---|
| `-HTC` | Hash Table com Encadeamento Exterior |
| `-HTO` | Hash Table com Endereçamento Aberto |
| `-AVL` | Árvore AVL |
| `-RB` | Árvore Red-Black |

**Exemplo de execução:**

```bash
./WordFrequency -AVL arquivo.txt
```

Os argumentos exatos e a ordem de utilização devem seguir a implementação presente em `main.cpp`.

---

## Saída Gerada

Ao finalizar o processamento, a aplicação gera um arquivo `.csv` contendo as palavras identificadas e suas respectivas frequências.

### Formato do arquivo

```csv
palavra,frequencia
algoritmo,5
estrutura,12
frequencia,8
programacao,3
```

Além dos resultados, a execução permite acompanhar as métricas de desempenho da estrutura selecionada.

Essas informações possibilitam comparar o comportamento das implementações considerando:

- Tempo de inserção e atualização.
- Número de comparações.
- Quantidade de rotações nas árvores.
- Quantidade de colisões nas tabelas hash.
- Quantidade de redimensionamentos (*rehashes*).

---

## Autores

Projeto desenvolvido como atividade acadêmica, com foco no estudo de estruturas de dados, algoritmos de busca, técnicas de hashing e análise de desempenho em C++.

**Desenvolvedores:**  
*Adicione aqui os nomes dos integrantes do grupo.*

---

