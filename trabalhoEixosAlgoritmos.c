//Trabalho feito por: Bernardo, Eduardo Sampaio e Juan
#include <stdio.h>
#include <string.h>

// Declaracao das funcoes
int login();
int escolherVeiculo(int pneus[3][4]);
void marcarPneus(int caminhao[3][4]);
void exibirPneus(int caminhao[3][4]);
void realizarRodizio(int caminhao[3][4]);

// Funcao de login
int login() {

    char usuario[20];
    char senha[20];

    printf("Digite as informacoes necessarias para avancar\n");

    printf("\nDigite o usuario: ");
    scanf("%19s", usuario);

    printf("Digite a senha: ");
    scanf("%19s", senha);

    if (strcmp(usuario, "uniavan") == 0 &&
        strcmp(senha, "123") == 0) {

        printf("\nUsuario identificado!\n");

        return 1;

    } else {

        printf("\nLogin ou senha incorretos!\n");

        return 0;
    }
}


// Funcao para escolher o veiculo
int escolherVeiculo(int pneus[3][4]) {

    int tipo;

    printf("\nEscolha o tipo de veiculo\n");

    printf("\n1 - Toco");
    printf("\n2 - Truck");
    printf("\n3 - Carreta 03 eixos");

    printf("\n\nEscolha o veiculo: ");
    scanf("%d", &tipo);

    while (tipo < 1 || tipo > 3) {

        printf("\nOpcao invalida!");
        printf("\nEscolha novamente: ");
        scanf("%d", &tipo);
    }

    // Inicializar todas as posicoes com -1
    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 4; j++) {

            pneus[i][j] = -1;
        }
    }

    // Configuracao do toco
    if (tipo == 1) {

        pneus[0][0] = 0;
        pneus[0][3] = 0;

        for (int j = 0; j < 4; j++) {

            pneus[1][j] = 0;
        }

        printf("\nToco selecionado!\n");
    }

    // Configuracao do truck
    else if (tipo == 2) {

        pneus[0][0] = 0;
        pneus[0][3] = 0;

        for (int j = 0; j < 4; j++) {

            pneus[1][j] = 0;
            pneus[2][j] = 0;
        }

        printf("\nTruck selecionado!\n");
    }

    // Configuracao da carreta
    else if (tipo == 3) {

        for (int i = 0; i < 3; i++) {

            for (int j = 0; j < 4; j++) {

                pneus[i][j] = 0;
            }
        }

        printf("\nCarreta 03 eixos selecionada!\n");
    }

    return tipo;
}


// Funcao para exibir os pneus
void exibirPneus(int caminhao[3][4]) {

    int numeroEixo = 1;

    printf("\n          --- DIANTEIRA ---\n");

    for (int i = 0; i < 3; i++) {

        int eixoExiste = 0;

        for (int j = 0; j < 4; j++) {

            if (caminhao[i][j] != -1) {
                eixoExiste = 1;
            }
        }

        if (eixoExiste == 0) {
            continue;
        }

        printf("Eixo %d: ", numeroEixo);
        numeroEixo++;

        for (int j = 0; j < 4; j++) {

            if (caminhao[i][j] == -1) {
                printf("       ");
            } else {
                printf("[ %3d ]", caminhao[i][j]);
            }

            if (j == 1) {
                printf("--O--");
            }
        }

        printf("\n");
    }

    printf("          --- TRASEIRA ---\n\n");
}


// Funcao para cadastrar os pneus
void marcarPneus(int caminhao[3][4]) {

    int verificou = 0;

    while (verificou != 1) {

        int pneuD = 1;
        int pneuI = 1;
        int pneuT = 1;

        int repetido = 0;

        // Cadastro dos numeros dos pneus
        for (int i = 0; i < 3; i++) {

            for (int j = 0; j < 4; j++) {

                if (caminhao[i][j] != -1) {

                    if (i == 0) {

                        printf("Digite o valor do pneu dianteiro %d: ", pneuD++);
                        scanf("%d", &caminhao[i][j]);

                    } else if (i == 1) {

                        printf("Digite o valor do pneu intermediario %d: ", pneuI++);
                        scanf("%d", &caminhao[i][j]);

                    } else if (i == 2) {

                        printf("Digite o valor do pneu traseiro %d: ", pneuT++);
                        scanf("%d", &caminhao[i][j]);
                    }
                }
            }

            printf("\n");
        }

        // Verificar se algum numero foi repetido ou e invalido
        for (int i = 0; i < 3; i++) {

            for (int j = 0; j < 4; j++) {

                if (caminhao[i][j] == -1) {
                    continue;
                }

                if (caminhao[i][j] <= 0) {
                    repetido = 1;
                }

                for (int x = 0; x < 3; x++) {

                    for (int y = 0; y < 4; y++) {

                        if (i == x && j == y) {
                            continue;
                        }

                        if (caminhao[i][j] == caminhao[x][y]) {
                            repetido = 1;
                        }
                    }
                }
            }
        }

        if (repetido == 0) {

            verificou = 1;

            printf("Os Pneus foram marcados!\n\n");

        } else {

            printf("Os pneus nao podem ser repetidos ou possuir valores invalidos!\n\n");
            printf("Cadastre os pneus novamente!\n\n");
        }
    }

    exibirPneus(caminhao);
}


// Funcao para realizar rodizio
void realizarRodizio(int caminhao[3][4]) {

    int pneu1, pneu2;

    int linha1 = -1, coluna1 = -1;
    int linha2 = -1, coluna2 = -1;

    exibirPneus(caminhao);

    printf("Digite o numero de fogo do 1o pneu: ");
    scanf("%d", &pneu1);

    printf("Digite o numero de fogo do 2o pneu: ");
    scanf("%d", &pneu2);

    if (pneu1 <= 0 || pneu2 <= 0) {

        printf("Numero de fogo invalido!\n\n");
        return;
    }

    if (pneu1 == pneu2) {

        printf("Os dois pneus sao o mesmo!\n\n");
        return;
    }

    // Procurar os pneus na matriz
    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 4; j++) {

            if (caminhao[i][j] == pneu1) {

                linha1 = i;
                coluna1 = j;
            }

            if (caminhao[i][j] == pneu2) {

                linha2 = i;
                coluna2 = j;
            }
        }
    }

    if (linha1 == -1) {

        printf("O pneu %d nao foi encontrado!\n\n", pneu1);
        return;
    }

    if (linha2 == -1) {

        printf("O pneu %d nao foi encontrado!\n\n", pneu2);
        return;
    }

    // Trocar os pneus de lugar
    int aux = caminhao[linha1][coluna1];

    caminhao[linha1][coluna1] = caminhao[linha2][coluna2];

    caminhao[linha2][coluna2] = aux;

    printf("\nRodizio realizado!\n");

    exibirPneus(caminhao);
}


// Funcao principal
int main() {

    int pneus[3][4];
    int tipo;
    int opcao;

    // Fazer login
    if (login() == 1) {

        // Escolher o veiculo
        tipo = escolherVeiculo(pneus);

        // Menu principal
        do {

            printf("\nEscolha uma opcao\n");

            printf("\n1 - Cadastrar pneus");
            printf("\n2 - Realizar rodizio");
            printf("\n3 - Listar pneus");
            printf("\n4 - Trocar veiculo");
            printf("\n0 - Sair");

            printf("\n\nEscolha uma opcao: ");
            scanf("%d", &opcao);

            switch (opcao) {

                case 1:

                    printf("\nCadastro de pneus.\n\n");

                    marcarPneus(pneus);

                    break;

                case 2:

                    printf("\nRodizio de pneus.\n\n");

                    realizarRodizio(pneus);

                    break;

                case 3:

                    printf("\nListagem de pneus.\n");

                    exibirPneus(pneus);

                    break;

                case 4:

                    tipo = escolherVeiculo(pneus);

                    break;

                case 0:

                    printf("\nSaindo do sistema...\n");

                    break;

                default:

                    printf("\nOpcao invalida!\n");
            }

        } while (opcao != 0);

    } else {

        printf("\nAcesso negado!\n");
    }

    return 0;
}
