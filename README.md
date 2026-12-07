<div align="center">

# 📊 WordFrequency

**Contagem e análise de frequência de palavras em C++, comparando quatro estruturas de dados.**

![C++](https://img.shields.io/badge/C%2B%2B-17%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Boost](https://img.shields.io/badge/Boost.Locale-required-blue?style=for-the-badge)
![CLI](https://img.shields.io/badge/interface-CLI-2ea44f?style=for-the-badge)
![Status](https://img.shields.io/badge/projeto-acadêmico-orange?style=for-the-badge)

</div>

Aplicação de linha de comando desenvolvida em **C++** para contagem e análise da frequência de palavras em arquivos `.txt`.

O objetivo é comparar o desempenho e o comportamento interno de quatro estruturas de dados utilizadas como dicionários:

| Sigla | Estrutura |
|:---:|---|
| `AVL` | Árvore AVL |
| `RB` | Árvore Red-Black |
| `HTC` | Hash Table com Encadeamento Exterior (*Separate Chaining*) |
| `HTO` | Hash Table com Endereçamento Aberto (*Open Addressing*) |

A aplicação oferece suporte à acentuação, normalização de palavras e ordenação lexicográfica utilizando a biblioteca **Boost.Locale**.

---

## 📑 Sumário

- [Visão Geral](#visão-geral)
- [Tecnologias e Bibliotecas](#tecnologias-e-bibliotecas)
- [Estruturas de Dados](#estruturas-de-dados)
- [Fluxo de Funcionamento](#fluxo-de-funcionamento)
- [Arquitetura do Projeto](#arquitetura-do-projeto)
- [Pré-requisitos](#pré-requisitos)
- [Instalação e Compilação](#instalação-e-compilação)
- [Como Utilizar](#como-utilizar)
- [Saída Gerada](#saída-gerada)
- [Autores](#autores)

---

## 🔎 Visão Geral

O WordFrequency analisa a frequência de palavras em documentos de texto e permite a comparação prática entre diferentes estruturas de dados.

Cada estrutura possui características próprias de organização, inserção, busca, remoção e balanceamento. Durante a execução, a aplicação coleta métricas internas que permitem avaliar não apenas o tempo de processamento, mas também o comportamento de cada implementação.

### ✨ Principais funcionalidades

- Leitura de arquivos `.txt`
- Identificação e normalização de palavras
- Suporte a caracteres acentuados
- Contagem de frequência de palavras
- Comparação entre quatro estruturas de dados
- Medição do tempo de execução
- Contabilização de rotações, colisões e rehashes
- Ordenação lexicográfica com suporte a acentuação
- Exportação dos resultados para arquivos `.csv`

---

## 🧰 Tecnologias e Bibliotecas

| Tecnologia | Aplicação |
|---|---|
| **C++17 ou superior** | Linguagem principal do projeto |
| **Boost.Locale** | Normalização e comparação de palavras com suporte a acentuação |
| **STL** | Estruturas auxiliares e algoritmos da biblioteca padrão |
| **`std::regex`** | Validação dos tokens |
| **`std::chrono`** | Medição do tempo de execução |
| **`g++` / `clang++`** | Compilação do projeto |

### Boost.Locale

A biblioteca desempenha um papel importante no tratamento de palavras em português e em outros idiomas com caracteres especiais. São utilizados principalmente:

- `boost::locale::generator`: configuração do locale.
- `boost::locale::to_lower`: conversão de palavras para letras minúsculas.
- `boost::locale::collator`: comparação e ordenação lexicográfica considerando as regras linguísticas do locale.

---

## 🧱 Estruturas de Dados

O projeto implementa quatro estruturas seguindo uma interface comum, permitindo que todas sejam utilizadas pelo mesmo fluxo de processamento.

```mermaid
classDiagram
    class dictionary~K, V~ {
        <<interface>>
        +create()
        +get()
        +length()
        +update()
        +contains()
        +insert()
        +remove()
        +clear()
    }
    dictionary <|-- DictHTC
    dictionary <|-- DictHTO
    dictionary <|-- dictAVL
    dictionary <|-- dictRB
```

### Interface Base: `dictionary`

📁 `structure/dictionary.h`

A interface `dictionary<K, V>` estabelece o contrato utilizado pelas implementações.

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

### 1. Hash Table com Encadeamento Exterior: `DictHTC`

📁 `structure/hashtables/dictHTC.h` · `structure/hashtables/dictHTC.tpp`

**Implementação**

- Vetor de listas duplamente encadeadas: `std::vector<std::list<std::pair<Key, Value>>>`.
- Inicialização com tamanho primo de 13 posições.
- Fator de carga máximo padrão de `0.7`.
- Tratamento de colisões por encadeamento exterior (*Separate Chaining*).
- Expansão dinâmica por meio de `rehash`.
- Redução da tabela quando o fator de ocupação fica abaixo de `0.2`.
- Iterador próprio para percorrer os elementos armazenados.

**Métricas coletadas**

| Método | Descrição |
|---|---|
| `get_rehashes_counter()` | Quantidade de redimensionamentos |
| `get_collision_counter()` | Quantidade de colisões registradas |

---

### 2. Hash Table com Endereçamento Aberto: `DictHTO`

📁 `structure/hashtables/dictHTO.h` · `structure/hashtables/dictHTO.tpp`

**Implementação**

- Vetor contíguo de estruturas `Bucket<Key, Value>`.
- Cada posição possui um dos estados:
  - `EMPTY`: posição nunca utilizada.
  - `ACTIVE`: posição ocupada.
  - `DELETED`: posição removida (*tombstone*).
- Inicialização com tamanho primo de 13 posições.
- Fator de carga máximo padrão de `0.4`.
- Tratamento de colisões por *Double Hashing*.
- Redimensionamento dinâmico com suporte a expansão e redução.

**Função de dispersão**

A resolução de colisões utiliza duas funções de hash:

$$
h(k,i) = \left(h_1(k) + i \cdot h_2(k)\right) \bmod M
$$

Onde:

$$
h_1(k) = \text{FNV1A}(k) \bmod M
$$

$$
h_2(k) = 1 + \left(\text{FNV1A}(k) \bmod (M-1)\right)
$$

Sendo $M$ o tamanho atual da tabela.

**Métricas coletadas**

| Método | Descrição |
|---|---|
| `get_rehashing_counter()` | Quantidade de redimensionamentos |
| `get_collision_counter()` | Quantidade de colisões registradas |

---

### 3. Árvore AVL: `dictAVL`

📁 `structure/trees/dictAVL.h` · `structure/trees/dictAVL.tpp` · `structure/trees/comparator.h`

A árvore AVL é uma árvore binária de busca autobalanceada que mantém o equilíbrio de seus nós por meio de rotações.

Cada nó `NodeAVL<K, V>` armazena:

- Chave e valor
- Altura do nó (`height`)
- Ponteiro para o filho esquerdo (`left`)
- Ponteiro para o filho direito (`right`)

O balanceamento ocorre após inserções e remoções, recalculando as alturas e verificando o fator de balanceamento:

$$
FB = h_{\text{esquerda}} - h_{\text{direita}}
$$

Quando $|FB| > 1$, são executadas rotações simples ou duplas.

**Rotações utilizadas:** `rotateLeft` e `rotateRight`.

**Características adicionais**

- Contabilização de rotações por meio de `getRotacoes()`.
- Iterador *in-order* implementado de forma iterativa.
- Uso de `std::stack` para percorrer os elementos em ordem crescente de chave.

---

### 4. Árvore Red-Black: `dictRB`

📁 `structure/trees/dictRB.h` · `structure/trees/dictRB.tpp` · `structure/trees/comparator.h`

A Red-Black é uma árvore binária de busca autobalanceada que utiliza propriedades de coloração para manter sua altura controlada.

Cada nó `NodeRB<K, V>` armazena:

- Chave e valor
- Cor (`RED` ou `BLACK`)
- Ponteiros para os nós filhos
- Ponteiro para o nó pai (`parent`)

O balanceamento é realizado por meio de recolorações e rotações, mantendo as propriedades fundamentais da estrutura.

| Método | Função |
|---|---|
| `fixInsert` | Restaura as propriedades após inserções |
| `fixRemove` | Restaura as propriedades após remoções |
| `rotateLeft` / `rotateRight` | Realizam as rotações necessárias |

**Características adicionais**

- Contabilização de rotações por meio de `getRotacoes()`.
- Iterador *in-order* iterativo utilizando `std::stack`.
- Percurso dos elementos em ordem crescente de chave.

---

### Função de Hash FNV-1a

📁 `structure/hashtables/fnv1a.h`

O projeto utiliza o algoritmo **FNV-1a de 64 bits** como função de dispersão nas tabelas hash.

| Constante | Valor |
|---|---|
| `OFFSET_BASIS` | `14695981039346656037ULL` |
| `PRIME` | `1099511628211ULL` |

A implementação possui sobrecargas de `operator()` para:

- `std::string`
- `const char*`
- Tipos primitivos genéricos

---

## 🔄 Fluxo de Funcionamento

```mermaid
flowchart LR
    A["📄 Arquivo .txt"] --> B["Reader<br/>tokenização e normalização"]
    B --> C["dictionary&lt;K, V&gt;<br/>contagem e métricas"]
    C --> D["Writer<br/>ordenação e exportação"]
    D --> E["📊 Arquivo .csv"]
```

### 1. Leitura, Tokenização e Normalização

**Responsável:** `Reader`

1. Abre o arquivo `.txt` e lê linha por linha.
2. Separa os tokens utilizando `std::stringstream`.
3. Remove aspas tipográficas e pontuações ASCII das extremidades.
4. Valida os tokens utilizando expressões regulares (`std::regex`).
5. Aceita palavras com caracteres acentuados e palavras compostas ligadas por hífen.
6. Converte as palavras válidas para minúsculas com `boost::locale::to_lower`.

### 2. Contagem de Frequência e Coleta de Métricas

**Responsável:** `dictionary<K, V>`

Cada palavra identificada é inserida na estrutura selecionada. Caso já exista, sua frequência é incrementada.

| Métrica | Árvores | Tabelas Hash |
|---|:---:|:---:|
| Tempo de execução | ✅ | ✅ |
| Comparações | ✅ | ✅ |
| Rotações | ✅ | ❌ |
| Colisões | ❌ | ✅ |
| Rehashes | ❌ | ✅ |

O tempo é medido com `std::chrono::high_resolution_clock` e apresentado em milissegundos.

### 3. Ordenação e Exportação

**Responsável:** `Writer`

- Nas árvores AVL e Red-Black, os elementos são percorridos em ordem lexicográfica por meio de iteradores *in-order*.
- Nas tabelas hash, os elementos ativos são extraídos e ordenados com `std::sort`.
- A ordenação utiliza o comparador `LocaleComparator`, baseado no *collator* primário do Boost.Locale.
- O resultado final é exportado para um arquivo `.csv`.

---

## 🗂️ Arquitetura do Projeto

```text
WordFrequency/
│
├── main.cpp
├── README.md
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

| Diretório/Arquivo | Responsabilidade |
|---|---|
| `main.cpp` | Interface CLI e fluxo principal da aplicação |
| `reader/` | Leitura, tokenização e normalização |
| `structure/` | Interface e implementações das estruturas de dados |
| `hashtables/` | Tabelas hash e função FNV-1a |
| `trees/` | Árvores AVL, Red-Black e comparadores |
| `writer/` | Formatação e exportação dos resultados |

---

## ✅ Pré-requisitos

- Compilador compatível com C++17 ou superior
- Biblioteca Boost.Locale instalada
- `g++` ou `clang++`
- Sistema operacional compatível com as dependências utilizadas

**Instalação das dependências no Ubuntu:**

```bash
sudo apt update
sudo apt install build-essential libboost-locale-dev
```

---

## ⚙️ Instalação e Compilação

```bash
# Clone o repositório
git clone <URL_DO_REPOSITORIO>

# Acesse o diretório
cd WordFrequency

# Compile
g++ -std=c++17 main.cpp -o WordFrequency -lboost_locale
```

> [!NOTE]
> Caso o projeto utilize outros arquivos `.cpp`, eles também devem ser incluídos no comando de compilação. Os arquivos `.tpp` são implementações de templates e precisam estar disponíveis por meio dos respectivos cabeçalhos.

---

## 🚀 Como Utilizar

A aplicação funciona por argumentos de linha de comando: selecione a estrutura desejada e informe o arquivo de texto a ser analisado.

| Argumento | Estrutura |
|:---:|---|
| `-HTC` | Hash Table com Encadeamento Exterior |
| `-HTO` | Hash Table com Endereçamento Aberto |
| `-AVL` | Árvore AVL |
| `-RB` | Árvore Red-Black |

**Exemplo:**

```bash
./WordFrequency -AVL arquivo.txt
```

> [!IMPORTANT]
> Os argumentos exatos e a ordem de utilização devem seguir a implementação presente em `main.cpp`.

---

## 📤 Saída Gerada

Ao finalizar, a aplicação gera um arquivo `.csv` com as palavras identificadas e suas frequências.

```csv
palavra,frequencia
algoritmo,5
estrutura,12
frequencia,8
programacao,3
```

Além dos resultados, a execução permite acompanhar as métricas de desempenho da estrutura selecionada, possibilitando comparar:

- Tempo de inserção e atualização
- Número de comparações
- Quantidade de rotações nas árvores
- Quantidade de colisões nas tabelas hash
- Quantidade de redimensionamentos (*rehashes*)

---

## 👥 Autores

Projeto desenvolvido como atividade acadêmica, com foco no estudo de estruturas de dados, algoritmos de busca, técnicas de hashing e análise de desempenho em C++.

**Desenvolvedores:**

<!-- Substitua pelos nomes e perfis do grupo -->
| Nome | GitHub |
|---|---|
| *Nome do integrante* | [@usuario](https://github.com/usuario) |
