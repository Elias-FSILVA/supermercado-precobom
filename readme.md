# Supermercado Preco Bom

Simulador de operacao de um supermercado desenvolvido em linguagem C.

## Integrantes

| Alunos |
| ---  |
| Bernardo  |
| Elias Felipe da Silva  |
| Jhardel |
| Pedro Lucas|

## Objetivo

O projeto tem como objetivo simular a rotina de um supermercado. A proposta
inclui o fluxo de clientes, carrinhos, produtos, estoque, prateleiras, filas e
caixas de atendimento.

Ao final da execucao, o programa deve gerar um relatorio consolidado da
atividade realizada durante a simulacao.

## Requisitos Da Simulacao

Conforme definido em `regrasdesimulação.txt`, a versao completa deve:

- Possuir 6 caixas de atendimento.
- Tornar alguns caixas temporariamente inoperantes de forma aleatoria.
- Gerar uma pilha de carrinhos com retirada controlada.
- Criar clientes e listas de compras aleatoriamente.
- Permitir que clientes percorram prateleiras e entrem em filas.
- Atender clientes conforme a ordem de chegada.
- Gerar produtos com EAN, nome, preco, peso e tipo.
- Organizar produtos por categoria, como alimentos, limpeza e bebidas.
- Controlar estoque limitado em multiplas prateleiras.
- Executar a simulacao por no minimo 10 minutos.
- Gerar um arquivo `.txt` com o resumo final.
- Considerar a diferenciacao de produtos no relatorio completo.

## Funcionalidades Implementadas

Esta etapa do projeto implementa a base dos caixas de atendimento:

- Inicializacao de 6 caixas configuraveis.
- Alternancia aleatoria entre os estados operante e inoperante.
- Retorno dos caixas apos um intervalo interno aleatorio.
- Exibicao periodica do estado dos caixas no terminal.
- Encerramento manual ao pressionar `Q`.
- Geracao do resumo final em `build/relatorios/`.

Clientes, carrinhos, filas, estoque, produtos e prateleiras ainda serao
incorporados nas proximas etapas. A duracao minima obrigatoria de 10 minutos
tambem ainda nao e bloqueada pelo programa: nesta etapa, `Q` encerra a
simulacao a qualquer momento.

## Estrutura Do Projeto

```text
supermercado_precobom/
|-- src/                    # Arquivos-fonte em C
|-- include/                # Cabecalhos e configuracoes
|-- build/                  # Objetos e executavel gerados pelo compilador
|-- docs/                   # Documentacao complementar
|-- lib/                    # Bibliotecas externas
|-- tests/                  # Testes automatizados
|-- Makefile                # Automacao da compilacao
|-- regrasdesimulação.txt   # Regras da atividade
`-- readme.md               # Documentacao principal
```

## Compilacao E Execucao

### Requisitos

- Windows
- GCC com MinGW
- GNU Make disponibilizado pelo comando `mingw32-make`

### Comandos

Compile o projeto:

```powershell
mingw32-make
```

Compile e execute:

```powershell
mingw32-make run
```

Remova os arquivos de compilacao:

```powershell
mingw32-make clean
```

## Uso

A simulacao avanca em tempo real. Durante a execucao, pressione `Q` para
encerrar e gerar o relatorio final.

O estado dos caixas aparece periodicamente no terminal. Quando um caixa fica
inoperante, a mensagem informa que o retorno acontecera em breve, sem expor o
intervalo aleatorio utilizado internamente.

## Configuracao

Os valores ajustaveis ficam em `include/config.h`:

| Constante | Finalidade |
| --- | --- |
| `NUM_CAIXAS` | Quantidade de caixas |
| `TEMPO_MIN_ATE_INOPERANCIA` | Menor intervalo ate um caixa parar |
| `TEMPO_MAX_ATE_INOPERANCIA` | Maior intervalo ate um caixa parar |
| `TEMPO_MIN_INOPERANTE` | Menor duracao da indisponibilidade |
| `TEMPO_MAX_INOPERANTE` | Maior duracao da indisponibilidade |
| `INTERVALO_EXIBICAO_STATUS` | Intervalo entre atualizacoes no terminal |

## Relatorio Final

Ao executar o programa pela pasta `build` e encerrar corretamente com `Q`, o
programa cria um arquivo com nome similar a
`build/relatorios/simulacao_20260530_142500.txt`.

O resumo apresenta:

- Tempo total da simulacao.
- Quantidade de vezes que cada caixa ficou inoperante.
- Tempo total de indisponibilidade de cada caixa.
- Quantidade de clientes atendidos por caixa.
- Quantidade de produtos processados por caixa.

Enquanto a logica de clientes ainda nao estiver implementada, os dois ultimos
valores permanecerao zerados.
