# Interpretador da linguagem L

Interpretador em C++ para a linguagem L, apresentada no capítulo 2 de *Computability, Complexity, and Languages*, de Martin D. Davis, Ron Sigal e Elaine J. Weyuker. Os programas ficam em [`commands/`](commands/) e usam as instruções de incremento, decremento e pulo condicional.

## Como compilar e executar

### Linux

Na raiz do projeto, entre em `src` e compile com o `g++`.

```bash
cd src
g++ -std=c++17 main.cpp
```

Execute o binário `a.out` a partir de `src`, pois o interpretador procura os programas em `../commands/`.

```text
./a.out [-v] [X1 X2 ...] nome_do_programa
```

### Windows

Com o `g++` do MinGW-w64 disponível no `PATH`, abra o PowerShell na raiz do projeto. Para instalar o compilador e configurar o `PATH`, siga o [guia de configuração do MinGW-w64 via MSYS2](https://code.visualstudio.com/docs/cpp/config-mingw#_installing-the-mingww64-toolchain).

```powershell
cd src
g++ -std=c++17 main.cpp -o a.exe
.\a.exe 10 40 soma
```

Execute o `a.exe` a partir de `src` para que o interpretador encontre a pasta `../commands/`.

Passe os valores de entrada como números naturais, na ordem `X1`, `X2`, …, e o nome do arquivo sem `.txt` como último argumento. Uma variável de entrada usada pelo programa sem valor fornecido começa em zero. As variáveis locais `Z1`, `Z2`, … e a variável de saída `Y` também começam em zero. Use `-v` como primeiro argumento para mostrar os snapshots da execução.

## Exemplos testados

No PowerShell, substitua `./a.out` por `.\a.exe` em cada exemplo.

| Comando | Resultado |
| --- | --- |
| `./a.out 10 40 soma` | `Y = 50` |
| `./a.out 9 4 subtracao` | `Y = 5` |
| `./a.out 6 7 produto` | `Y = 42` |
| `./a.out 17 5 divisao` | `Y = 3` |
| `./a.out 17 5 resto` | `Y = 2` |
| `./a.out 4 4 igualdade` | `Y = 1` |
| `./a.out 2 5 potencia` | `Y = 32` |
| `./a.out 5 fatorial` | `Y = 120` |
| `./a.out 7 atribuicao` | `Y = 7` |

## Como escrever um programa em L

Salve o programa como um arquivo `.txt` em `commands/`. Escreva uma instrução por linha, sem números de linha, e separe suas partes com espaços. Na tabela, `V` representa uma variável como `X1`, `Z1` ou `Y`, e `L` representa um rótulo.

| Instrução | Comportamento |
| --- | --- |
| `V <- V + 1` | Soma 1 à variável e avança para a próxima instrução. |
| `V <- V - 1` | Subtrai 1 da variável e avança. Se o valor já for zero, ele permanece em zero. |
| `IF V != 0 GOTO L` | Se `V` for diferente de zero, pula para a primeira instrução marcada com `L`. Se `V` for zero, avança para a próxima instrução. |

Para rotular uma instrução, escreva `[L]` seguido de um espaço antes dela. No `GOTO`, escreva o nome do rótulo sem os colchetes. Um pulo executado para um rótulo ausente encerra o programa.

O programa [`atribuicao.txt`](commands/atribuicao.txt) transfere o valor de `X1` para `Y` por meio de incrementos e decrementos. O pulo para `E` encerra a execução.

```text
[A] IF X1 != 0 GOTO B
    Z1 <- Z1 + 1
    IF Z1 != 0 GOTO E
[B] X1 <- X1 - 1
    Y <- Y + 1
    Z1 <- Z1 + 1
    IF Z1 != 0 GOTO A
```

## Snapshots

Um snapshot tem a forma `(i, {variáveis e valores})`. O número `i` indica a próxima instrução a executar e as chaves contêm o estado atual das variáveis. Com `-v`, o interpretador imprime o snapshot inicial, com `i = 1`, e o snapshot resultante de cada instrução executada. Em um programa de `n` instruções, `i = n + 1` indica o estado terminal.

No PowerShell, execute `.\a.exe -v 1 atribuicao` para obter a saída abaixo.

```console
$ ./a.out -v 1 atribuicao
(1, {X1 = 1, Z1 = 0, Y = 0})
(4, {X1 = 1, Z1 = 0, Y = 0})
(5, {X1 = 0, Z1 = 0, Y = 0})
(6, {X1 = 0, Z1 = 0, Y = 1})
(7, {X1 = 0, Z1 = 1, Y = 1})
(1, {X1 = 0, Z1 = 1, Y = 1})
(2, {X1 = 0, Z1 = 1, Y = 1})
(3, {X1 = 0, Z1 = 2, Y = 1})
(8, {X1 = 0, Z1 = 2, Y = 1})
Y = 1
```

O primeiro pulo muda a próxima instrução de `1` para `4` sem alterar as variáveis. Como `atribuicao.txt` tem sete instruções, o snapshot com `i = 8` encerra a execução.

## Tratamento dos comandos e arquitetura

1. **Leitura e numeração.** [`src/main.cpp`](src/main.cpp) lê o arquivo linha por linha e guarda as instruções em um `vector<string>`, na ordem em que aparecem. A posição `0` fica reservada, então o índice no vetor corresponde ao número da instrução, a partir de `1`.
2. **Separação das instruções.** Um `stringstream` divide cada linha em partes separadas por espaços em branco. Antes de executar o programa, o interpretador percorre o vetor para registrar as variáveis e os rótulos. Os colchetes são retirados do rótulo antes de registrar seu nome completo.
3. **Armazenamento do estado.** A classe `LanguageL`, em [`src/L.hpp`](src/L.hpp), usa dois `map<string, int>` para associar os nomes de `X` e `Z` aos seus valores e outro para associar cada rótulo ao número da sua primeira instrução. A classe mantém `Y` e o número da próxima instrução em campos próprios.
4. **Execução.** O número da próxima instrução é usado para buscar a linha no vetor. A linha é separada novamente, e `process_ins` ignora o rótulo inicial, quando presente, e identifica o comando por `+`, `-` ou `IF`. A operação atualiza os valores e a posição da próxima instrução.

## Limitações

- O interpretador aceita as três instruções básicas. Para usar um exemplo do livro com macros, expanda-as manualmente antes de executar.
- A grafia do rótulo precisa ser idêntica na declaração e no pulo. Por exemplo, `[A1]` corresponde a `GOTO A1`, enquanto `[A]` corresponde a `GOTO A`.
- O interpretador pressupõe programas e entradas válidos. Não há verificação da sintaxe dos comandos nem tratamento de exceções de conversão ou execução.
