#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO_CONTAS "contas.dat"
#define TAM_NOME 60
#define LIMITE_CLIENTES 100

typedef struct {
    int ativo;
    int numeroConta;
    char nome[TAM_NOME];
    double saldo;
} Cliente;

void limparEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void lerTexto(const char *mensagem, char *destino, int tamanho) {
    printf("%s", mensagem);
    if (fgets(destino, tamanho, stdin) != NULL) {
        destino[strcspn(destino, "\n")] = '\0';
    }
}

int lerInteiro(const char *mensagem) {
    int valor;

    printf("%s", mensagem);
    while (scanf("%d", &valor) != 1) {
        printf("Entrada invalida. Digite um numero inteiro: ");
        limparEntrada();
    }
    limparEntrada();

    return valor;
}

double lerDouble(const char *mensagem) {
    double valor;

    printf("%s", mensagem);
    while (scanf("%lf", &valor) != 1) {
        printf("Entrada invalida. Digite um valor numerico: ");
        limparEntrada();
    }
    limparEntrada();

    return valor;
}

long deslocamentoRegistro(int posicao) {
    return (long)posicao * sizeof(Cliente);
}

int posicaoValida(int posicao) {
    return posicao >= 0 && posicao < LIMITE_CLIENTES;
}

void cadastrarCliente(FILE *arquivo) {
    Cliente cliente;
    int posicao = lerInteiro("Posicao para cadastrar (0 a 99): ");

    if (!posicaoValida(posicao)) {
        printf("Posicao invalida.\n");
        return;
    }

    cliente.ativo = 1;
    cliente.numeroConta = lerInteiro("Numero da conta: ");
    lerTexto("Nome do cliente: ", cliente.nome, TAM_NOME);
    cliente.saldo = lerDouble("Saldo inicial: ");

    if (fseek(arquivo, deslocamentoRegistro(posicao), SEEK_SET) != 0) {
        printf("Erro ao acessar a posicao informada.\n");
        return;
    }

    if (fwrite(&cliente, sizeof(Cliente), 1, arquivo) != 1) {
        printf("Erro ao gravar cliente.\n");
        return;
    }

    fflush(arquivo);
    printf("Cliente cadastrado na posicao %d.\n", posicao);
}

int buscarClientePorConta(FILE *arquivo, int numeroConta, Cliente *clienteEncontrado, int *posicaoEncontrada) {
    Cliente cliente;
    int posicao = 0;

    rewind(arquivo);

    while (fread(&cliente, sizeof(Cliente), 1, arquivo) == 1) {
        if (cliente.ativo && cliente.numeroConta == numeroConta) {
            if (clienteEncontrado != NULL) {
                *clienteEncontrado = cliente;
            }
            if (posicaoEncontrada != NULL) {
                *posicaoEncontrada = posicao;
            }
            return 1;
        }
        posicao++;
    }

    return 0;
}

void exibirCliente(const Cliente *cliente, int posicao) {
    printf("\nPosicao: %d\n", posicao);
    printf("Conta: %d\n", cliente->numeroConta);
    printf("Nome: %s\n", cliente->nome);
    printf("Saldo: R$ %.2f\n", cliente->saldo);
}

void consultarCliente(FILE *arquivo) {
    Cliente cliente;
    int posicao;
    int numeroConta = lerInteiro("Numero da conta para consulta: ");

    if (buscarClientePorConta(arquivo, numeroConta, &cliente, &posicao)) {
        exibirCliente(&cliente, posicao);
    } else {
        printf("Cliente nao encontrado.\n");
    }
}

void atualizarSaldo(FILE *arquivo) {
    Cliente cliente;
    int posicao;
    int numeroConta = lerInteiro("Numero da conta para atualizar saldo: ");

    if (!buscarClientePorConta(arquivo, numeroConta, &cliente, &posicao)) {
        printf("Cliente nao encontrado.\n");
        return;
    }

    exibirCliente(&cliente, posicao);
    cliente.saldo = lerDouble("Novo saldo: ");

    if (fseek(arquivo, deslocamentoRegistro(posicao), SEEK_SET) != 0) {
        printf("Erro ao acessar o registro.\n");
        return;
    }

    if (fwrite(&cliente, sizeof(Cliente), 1, arquivo) != 1) {
        printf("Erro ao atualizar saldo.\n");
        return;
    }

    fflush(arquivo);
    printf("Saldo atualizado com sucesso.\n");
}

void encerrarConta(FILE *arquivo) {
    Cliente cliente;
    int posicao;
    int numeroConta = lerInteiro("Numero da conta para encerrar: ");

    if (!buscarClientePorConta(arquivo, numeroConta, &cliente, &posicao)) {
        printf("Cliente nao encontrado.\n");
        return;
    }

    cliente.ativo = 0;

    if (fseek(arquivo, deslocamentoRegistro(posicao), SEEK_SET) != 0) {
        printf("Erro ao acessar o registro.\n");
        return;
    }

    if (fwrite(&cliente, sizeof(Cliente), 1, arquivo) != 1) {
        printf("Erro ao encerrar conta.\n");
        return;
    }

    fflush(arquivo);
    printf("Conta encerrada com sucesso.\n");
}

void listarClientes(FILE *arquivo) {
    Cliente cliente;
    int posicao = 0;
    int encontrou = 0;

    rewind(arquivo);

    printf("\n=== Clientes cadastrados ===\n");
    while (fread(&cliente, sizeof(Cliente), 1, arquivo) == 1) {
        if (cliente.ativo) {
            exibirCliente(&cliente, posicao);
            encontrou = 1;
        }
        posicao++;
    }

    if (!encontrou) {
        printf("Nenhum cliente ativo cadastrado.\n");
    }
}

void repetirListagemComRewind(FILE *arquivo) {
    printf("\nLeitura reiniciada com rewind().\n");
    rewind(arquivo);
    listarClientes(arquivo);
}

FILE *abrirArquivo(void) {
    FILE *arquivo = fopen(ARQUIVO_CONTAS, "r+b");

    if (arquivo == NULL) {
        arquivo = fopen(ARQUIVO_CONTAS, "w+b");
    }

    return arquivo;
}

void mostrarMenu(void) {
    printf("\n=== Sistema de manutencao de contas ===\n");
    printf("1. Cadastrar um novo cliente em uma posicao especifica\n");
    printf("2. Consultar um cliente pelo numero da conta\n");
    printf("3. Atualizar o saldo de um cliente\n");
    printf("4. Encerrar conta (remover cliente)\n");
    printf("5. Listar todos os clientes\n");
    printf("6. Restaurar leitura do inicio com rewind() e repetir listagem\n");
    printf("7. Encerrar\n");
}

int main(void) {
    FILE *arquivo = abrirArquivo();
    int opcao;

    if (arquivo == NULL) {
        printf("Nao foi possivel abrir o arquivo de contas.\n");
        return 1;
    }

    do {
        mostrarMenu();
        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1:
                cadastrarCliente(arquivo);
                break;
            case 2:
                consultarCliente(arquivo);
                break;
            case 3:
                atualizarSaldo(arquivo);
                break;
            case 4:
                encerrarConta(arquivo);
                break;
            case 5:
                listarClientes(arquivo);
                break;
            case 6:
                repetirListagemComRewind(arquivo);
                break;
            case 7:
                printf("Sistema encerrado.\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 7);

    fclose(arquivo);
    return 0;
}
