# Sistema de manutencao de contas

Este projeto resolve o exercicio criando um sistema em C para manutencao de contas bancarias usando arquivo binario com registros de tamanho fixo.

## Arquivos

- `main.c`: codigo-fonte do sistema.
- `contas.dat`: arquivo binario criado automaticamente quando o programa e executado.

## Estrutura do registro

Cada cliente e salvo em uma `struct Cliente`:

```c
typedef struct {
    int ativo;
    int numeroConta;
    char nome[60];
    double saldo;
} Cliente;
```

O campo `ativo` indica se o registro esta em uso. Quando uma conta e encerrada, o registro nao precisa ser apagado fisicamente do arquivo; o programa apenas grava `ativo = 0`, marcando aquela posicao como removida.

Como a estrutura tem tamanho fixo, cada registro ocupa sempre `sizeof(Cliente)` bytes no arquivo binario. Isso permite acessar diretamente uma posicao usando `fseek()`.

## Funcionalidades do menu

O sistema apresenta as opcoes pedidas no exercicio:

1. Cadastrar um novo cliente em uma posicao especifica.
2. Consultar um cliente pelo numero da conta.
3. Atualizar o saldo de um cliente.
4. Encerrar conta, removendo logicamente o cliente.
5. Listar todos os clientes ativos.
6. Restaurar a leitura do arquivo do inicio com `rewind()` e repetir a listagem.
7. Encerrar o programa.

## Uso de arquivo binario

O arquivo e aberto com:

```c
fopen("contas.dat", "r+b")
```

Se ele ainda nao existir, o programa cria o arquivo com:

```c
fopen("contas.dat", "w+b")
```

Assim, o mesmo arquivo pode ser lido e escrito em modo binario.

## Uso de fseek()

Para cadastrar, atualizar ou remover um registro em uma posicao especifica, o programa calcula o deslocamento dentro do arquivo:

```c
(long)posicao * sizeof(Cliente)
```

Depois move o ponteiro do arquivo para esse ponto:

```c
fseek(arquivo, deslocamentoRegistro(posicao), SEEK_SET)
```

Isso permite gravar diretamente na posicao desejada, sem precisar percorrer todos os registros anteriores.

## Uso de fread() e fwrite()

A leitura dos registros e feita com `fread()`:

```c
fread(&cliente, sizeof(Cliente), 1, arquivo)
```

A gravacao dos registros e feita com `fwrite()`:

```c
fwrite(&cliente, sizeof(Cliente), 1, arquivo)
```

Essas funcoes leem e escrevem a estrutura inteira diretamente no arquivo binario.

## Uso de rewind()

Para listar clientes, o programa usa `rewind()` antes da leitura:

```c
rewind(arquivo)
```

Isso retorna o ponteiro do arquivo para o inicio. A opcao 6 do menu demonstra explicitamente esse recurso, restaurando a leitura do inicio e repetindo a listagem.

## Como compilar

Com GCC:

```bash
gcc main.c -o manutencao_contas
```

No Windows, tambem pode ser usado:

```bash
gcc main.c -o manutencao_contas.exe
```

## Como executar

No Linux/macOS:

```bash
./manutencao_contas
```

No Windows:

```bash
.\manutencao_contas.exe
```

## Observacoes

- As posicoes validas vao de 0 a 99, definidas por `LIMITE_CLIENTES`.
- A consulta, atualizacao e remocao procuram o cliente pelo numero da conta.
- A listagem mostra apenas registros ativos.
- O arquivo `contas.dat` permanece salvo apos encerrar o programa, mantendo os dados para execucoes futuras.
