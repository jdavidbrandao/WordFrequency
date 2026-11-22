# WordFrequency

Aplicação de linha de comando em **C++** para contagem e análise de frequência de palavras em arquivos `.txt`, desenvolvida para comparar o desempenho e o comportamento interno de quatro estruturas de dicionário (`AVL`, `Red-Black`, `Hash Table com Encadeamento Exterior` e `Hash Table com Endereçamento Aberto`) com suporte a acentuação e ordenação lexicográfica via **Boost.Locale**[cite: 1, 2, 4, 8, 10, 13, 17].

---

## Sumário

- [Visão Geral do Funcionamento](#visão-geral-do-funcionamento)
- [Tecnologias e Bibliotecas](#tecnologias-e-bibliotecas)
- [Estruturas de Dados Implementadas](#estruturas-de-dados-implementadas)
  - [Interface Base (`dictionary`)](#interface-base-dictionary)
  - [1. Tabela Hash com Encadeamento Exterior (`DictHTC`)](#1-tabela-hash-com-encadeamento-exterior-dicthtc)
  - [2. Tabela Hash com Endereçamento Aberto (`DictHTO`)](#2-tabela-hash-com-endereçamento-aberto-dicthto)
  - [3. Árvore AVL (`dictAVL`)](#3-árvore-avl-dictavl)
  - [4. Árvore Rubro-Negra / Red-Black (`dictRB`)](#4-árvore-rubro-negra--red-black-dictrb)
  - [Função de Hash FNV-1a (`FNV1A`)](#função-de-hash-fnv-1a-fnv1a)
- [Arquitetura e Estrutura de Pastas](#arquitetura-e-estrutura-de-pastas)
- [Pré-requisitos e Instalação](#pré-requisitos-e-instalação)
- [Compilação](#compilação)
- [Como Usar](#como-usar)
- [Saída Gerada](#saída-gerada)
- [Autores](#autores)

---

## Visão Geral do Funcionamento

O processamento de um arquivo de texto ocorre em três etapas bem definidas[cite: 13, 14, 15, 16, 17]:

1. **Leitura, Tokenização e Normalização (`Reader`):**
   - Abre o arquivo `.txt` linha por linha e separa os tokens por espaços em branco (`std::stringstream`)[cite: 13, 14].
   - Remove aspas tipográficas (`«`, `»`, `“`, `”`, `‘`, `’`) e pontuações ASCII nas extremidades de cada palavra[cite: 14].
   - Valida o token via expressão regular (`std::regex`), aceitando apenas palavras formadas por letras (incluindo caracteres acentuados) e palavras compostas ligadas por hífen[cite: 14].
   - Converte todas as palavras válidas para letras minúsculas respeitando o *locale* do sistema (`boost::locale::to_lower`)[cite: 13, 14].

2. **Contagem de Frequência e Coleta de Métricas (`dictionary<K, V>`):**
   - Insere ou incrementa a contagem de cada palavra na estrutura de dados escolhida via argumento de linha de comando[cite: 12, 17].
   - Mede o tempo total de inserção/atualização em milissegundos usando `std::chrono::high_resolution_clock`.
   - Contabiliza métricas estruturais internas durante a execução[cite: 2, 4, 8, 10, 17]:
     - **Árvores (`-AVL` e `-RB`):** número de rotações realizadas para manter o balanceamento (`getRotacoes()`) e número de comparações[cite: 8, 9, 10, 11, 17].
     - **Tabelas Hash (`-HTC` e `-HTO`):** número de *rehashes* (redimensionamentos dinâmicos) e contador de colisões/comparações[cite: 2, 3, 4, 5, 17].

3. **Ordenação e Exportação CSV (`Writer`):**
   - Nas árvores (`dictAVL` e `dictRB`), os pares já são percorridos em ordem alfabética através de iteradores *in-order* iterativos baseados em pilha (`std::stack`)[cite: 8, 9, 10, 11, 17].
   - Nas tabelas hash (`DictHTC` e `DictHTO`), os elementos ativos são extraídos e ordenados com `std::sort` utilizando o *collator* primário do **Boost.Locale** (`LocaleComparator`), garantindo que palavras acentuadas sejam ordenadas corretamente[cite: 2, 3, 4, 5, 17].
   - Grava o resultado final em um arquivo `.csv` com cabeçalho `palavra,frequencia`[cite: 15, 16, 17].

---

## Tecnologias e Bibliotecas

- **Linguagem:** C++ (C++17 ou superior), utilizando programação genérica com *templates* organizados em arquivos de cabeçalho (`.h`) e implementação (`.tpp`).
- **Boost.Locale (`-lboost_locale`):**
  - `boost::locale::generator` para configuração do *locale* do ambiente[cite: 14].
  - `boost::locale::to_lower` para normalização de caixa baixa com suporte a caracteres acentuados[cite: 14].
  - `boost::locale::collator` (`collate_level::primary`) para comparação e ordenação lexicográfica sensível a acentuação.
- **Biblioteca Padrão C++ (STL):** `<vector>`, `<list>`, `<stack>`, `<regex>`, `<chrono>`, `<fstream>`, `<sstream>`, `<algorithm>`, `<functional>`, `<cmath>`, `<cstdint>`[cite: 2, 4, 6, 8, 10, 13, 15, 17].
- **Compilador:** `g++` ou `clang++`[cite: 1].

---

## Estruturas de Dados Implementadas

### Interface Base (`dictionary`)
Definida em `structure/dictionary.h`, estabelece o contrato polimórfico `dictionary<K, V>` implementado por todas as estruturas do projeto, exigindo os métodos `create`, `get`, `length`, `update`, `contains`, `insert`, `remove` e `clear`[cite: 1, 2, 4, 8, 10, 12].

---

### 1. Tabela Hash com Encadeamento Exterior (`DictHTC`)
- **Arquivos:** `structure/hashtables/dictHTC.h` e `structure/hashtables/dictHTC.tpp`[cite: 1, 2, 3].
- **Implementação:**
  - Vetor de listas duplamente encadeadas (`std::vector<std::list<std::pair<Key, Value>>>`)[cite: 2, 3].
  - Inicializada com tamanho primo (`find_next_prime(12)` = `13`) e fator de carga máximo padrão de `0.7`[cite: 2, 3].
  - Quando o fator de carga ultrapassa o limite, realiza expansão (`rehash`) para o próximo número primo[cite: 2, 3]. Também suporta redução (`rehash_down`) quando a ocupação cai abaixo de `0.2`[cite: 2, 3].
  - Registra métricas via `get_rehashes_counter()` e `get_collision_counter()`[cite: 2, 3].
  - Possui iterador próprio que percorre os *buckets* ocupados e suas respectivas listas[cite: 2, 3].

---

### 2. Tabela Hash com Endereçamento Aberto (`DictHTO`)
- **Arquivos:** `structure/hashtables/dictHTO.h` e `structure/hashtables/dictHTO.tpp`[cite: 1, 4, 5].
- **Implementação:**
  - Vetor contíguo de `Bucket<Key, Value>`, onde cada posição possui um estado (`EMPTY`, `ACTIVE` ou `DELETED` / *tombstone*) para permitir remoções sem quebrar cadeias de sondagem[cite: 4, 5].
  - Inicializada com tamanho primo (`find_next_prime(12)` = `13`) e fator de carga máximo padrão de `0.4`[cite: 4, 5].
  - **Resolução de colisões por Hashing Duplo:**
    $$\text{hash\_code}(k, i) = (\text{hash}_1(k) + i \cdot \text{hash}_2(k)) \bmod M$$
    onde $\text{hash}_1(k) = \text{FNV1A}(k) \bmod M$ e $\text{hash}_2(k) = 1 + (\text{FNV1A}(k) \bmod (M - 1))$[cite: 5, 6].
  - Suporta redimensionamento dinâmico (`rehash` e `rehash_down`) e contabiliza métricas via `get_rehashing_counter()` e `get_collision_counter()`[cite: 4, 5].

---

### 3. Árvore AVL (`dictAVL`)
- **Arquivos:** `structure/trees/dictAVL.h`, `structure/trees/dictAVL.tpp` e `structure/trees/comparator.h`[cite: 1, 7, 8, 9].
- **Implementação:**
  - Árvore binária de busca estritamente balanceada com nós `NodeAVL<K, V>` armazenando altura (`height`) e ponteiros `left` e `right`[cite: 8, 9].
  - Após cada inserção ou remoção, percorre o caminho de volta até a raiz recalculando alturas e fatores de balanceamento ($\text{FB} = h_{\text{esq}} - h_{\text{dir}}$), executando rotações simples ou duplas (`rotateLeft` e `rotateRight`) sempre que $\vert{}\text{FB}\vert{} > 1$[cite: 8, 9].
  - Contabiliza rotações via `getRotacoes()`[cite: 8, 9].
  - Implementa iterador *in-order* iterativo usando `std::stack`, evitando recursão profunda e estouro de pilha[cite: 8, 9].

---

### 4. Árvore Rubro-Negra / Red-Black (`dictRB`)
- **Arquivos:** `structure/trees/dictRB.h`, `structure/trees/dictRB.tpp` e `structure/trees/comparator.h`[cite: 1, 7, 10, 11].
- **Implementação:**
  - Árvore binária de busca autobalanceada com nós `NodeRB<K, V>` contendo cor (`RED` ou `BLACK`) e ponteiro para o nó pai (`parent`)[cite: 10, 11].
  - Mantém as invariantes da árvore Red-Black após inserções (`fixInsert`) e remoções (`fixRemove`) por meio de recolorações e rotações (`rotateLeft` / `rotateRight`)[cite: 10, 11].
  - Contabiliza o número de rotações realizadas via `getRotacoes()`[cite: 10, 11].
  - Também conta com iterador *in-order* iterativo baseado em `std::stack`[cite: 10, 11].

---

### Função de Hash FNV-1a (`FNV1A`)
- **Arquivo:** `structure/hashtables/fnv1a.h`[cite: 1, 6].
- **Implementação:** Algoritmo **FNV-1a de 64 bits** (`OFFSET_BASIS = 14695981039346656037ULL`, `PRIME = 1099511628211ULL`), com sobrecargas de `operator()` para `std::string`, `const char*` e tipos primitivos genéricos[cite: 6].

---

## Arquitetura e Estrutura de Pastas

```text
WordFrequency/
├── main.cpp                      # Interface CLI, medição de tempo/métricas, ordenação e fluxo principal
├── README.txt                    # Instruções originais do repositório
├── .gitignore                    # Arquivos ignorados pelo Git
├── reader/
│   ├── reader.h                  # Declaração da classe Reader
│   └── reader.tpp                # Leitura de arquivos .txt, validação via regex e normalização Boost.Locale
├── structure/
│   ├── dictionary.h              # Superclasse abstrata dictionary<K, V>
│   ├── hashtables/
│   │   ├── fnv1a.h               # Função de hash FNV-1a (64 bits)
│   │   ├── dictHTC.h             # Cabeçalho da Tabela Hash com encadeamento exterior
│   │   ├── dictHTC.tpp           # Implementação da DictHTC
│   │   ├── dictHTO.h             # Cabeçalho da Tabela Hash com endereçamento aberto
│   │   └── dictHTO.tpp           # Implementação da DictHTO
│   └── trees/
│       ├── comparator.h          # Comparador genérico padrão (DefaultComparator)
│       ├── dictAVL.h             # Cabeçalho da Árvore AVL
│       ├── dictAVL.tpp           # Implementação da dictAVL
│       ├── dictRB.h              # Cabeçalho da Árvore Red-Black
│       └── dictRB.tpp            # Implementação da dictRB
└── writer/
    ├── writer.h                  # Declaração da classe Writer
    └── writer.tpp                # Escrita formatada de pares chave-valor em .csv
