#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "lista_projeto.h"

void fichaPaciente(paciente *ptr_p);
void fichaRegisto(paciente *ptr_p, registo *ptr_r);
void capitalizarNome(char *nome);

static void lerTexto(char *destino, size_t tamanho) {
    if (fgets(destino, (int)tamanho, stdin) == NULL) {
        printf("\nEntrada terminada. A fechar o programa...\n");
        exit(EXIT_SUCCESS);
    }

    size_t comprimento = strcspn(destino, "\n");
    if (destino[comprimento] == '\n') {
        destino[comprimento] = '\0';
        return;
    }

    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static int lerInteiro(void) {
    char linha[50];
    char *fim;
    lerTexto(linha, sizeof(linha));
    long valor = strtol(linha, &fim, 10);
    return fim == linha || *fim != '\0' ? -1 : (int)valor;
}

static double lerReal(void) {
    char linha[50];
    char *fim;
    lerTexto(linha, sizeof(linha));
    double valor = strtod(linha, &fim);
    return fim == linha || *fim != '\0' ? -1.0 : valor;
}

static int maiorID(pListaPaciente lista) {
    int maior = 0;
    for (pListaPaciente atual = lista->prox; atual != NULL; atual = atual->prox) {
        if (atual->pacienteLista.ID > maior) maior = atual->pacienteLista.ID;
    }
    return maior;
}

int main() {
    int opcao;
    pListaPaciente plista;
    pListaRegisto rlista;
    plista = criaPaciente();
    rlista = criaRegisto();
    paciente p = {0, "", "", "", 0, ""};
    registo r;

    carregarPacientes(plista);
    carregarRegistros(rlista, plista);
    p.ID = maiorID(plista);

    while (1) {
        printf("------------------MENU------------------\n\n1. Introduzir novo paciente\n2. Adicionar novo registro acerca dum paciente\n3. Lista de pacientes\n4. Ver informação acerca dum paciente\n5. Ver paciente(s) com tensão máxima acima dum determinado valor\n6. Eliminar paciente do sistema\n0. Fechar programa\n\nDigite o número a que pretende aceder: ");
        opcao = lerInteiro();

        switch (opcao) {
            case 0:
                destroiRegisto(rlista);
                destroiPaciente(plista);
                printf("A fechar o programa...\n");
                return 0;
            case 1:
                fichaPaciente(&p);
                inserePaciente(plista, p);
                salvarPacientes(plista);
                break;
            case 2:
                printf("\nDigite o nome do paciente para adicionar o registo: ");
                char nomePaciente[50];
                lerTexto(nomePaciente, sizeof(nomePaciente)); // Remove newline character
                capitalizarNome(nomePaciente);
                pListaPaciente pacienteEncontrado = pesquisaPaciente(plista, nomePaciente);
                if (pacienteEncontrado == NULL) {
                    printf("Paciente não encontrado!\n");
                } else {
                    fichaRegisto(&(pacienteEncontrado->pacienteLista), &r);
                    insereRegisto(rlista, r);
                    salvarRegistros(rlista);
                }
                break;
            case 3:
                imprimePaciente(plista);
                break;
            case 4:
                printf("\nDigite o nome do paciente para ver as informações e registros associados: ");
                char nomePacienteInfo[50];
                lerTexto(nomePacienteInfo, sizeof(nomePacienteInfo)); // Remove newline character
                capitalizarNome(nomePacienteInfo);

                pListaPaciente pacienteInfo = pesquisaPaciente(plista, nomePacienteInfo);
                if (pacienteInfo == NULL) {
                    printf("Paciente não encontrado!\n");
                } else {
                    // Exibe informações do paciente
                    printf("\nInformações do paciente:\n");
                    printf("ID: %d\n", pacienteInfo->pacienteLista.ID);
                    printf("Nome: %s\n", pacienteInfo->pacienteLista.nome);
                    printf("Data de Nascimento: %s\n", pacienteInfo->pacienteLista.data);
                    printf("Cartão de Cidadão: %s\n", pacienteInfo->pacienteLista.CC);
                    printf("Telefone: +351 %d\n", pacienteInfo->pacienteLista.telefone);
                    printf("Email: %s\n", pacienteInfo->pacienteLista.email);

                    // Procura e exibe registros associados ao paciente
                    printf("\nRegistros associados ao paciente:\n");
                    pListaRegisto registroAtual = rlista->prox;
                    while (registroAtual != NULL) {
                        if (registroAtual->registoLista.ID->ID == pacienteInfo->pacienteLista.ID) {
                            printf("Data do Registro: %s\n", registroAtual->registoLista.data);
                            printf("Tensão Máxima: %d\n", registroAtual->registoLista.t_max);
                            printf("Tensão Mínima: %d\n", registroAtual->registoLista.t_min);
                            printf("Peso: %.2lf\n", registroAtual->registoLista.peso);
                            printf("Altura: %d\n", registroAtual->registoLista.altura);
                        }
                        registroAtual = registroAtual->prox;
                    }
                }
                break;

            
            case 5:

                printf("\nDigite o valor da tensão máxima para procurar pacientes: ");
                int tensaoMax;
                tensaoMax = lerInteiro();

                // Coletar registros que atendem ao critério
                PacienteTensao *head = NULL;
                pListaPaciente pacienteAtual = plista->prox;

                while (pacienteAtual != NULL) {
                    pListaRegisto registroAtual = rlista->prox;
                    while (registroAtual != NULL) {
                        if (registroAtual->registoLista.ID->ID == pacienteAtual->pacienteLista.ID &&
                            registroAtual->registoLista.t_max > tensaoMax) {

                            PacienteTensao *novo = (PacienteTensao *)malloc(sizeof(PacienteTensao));
                            novo->ptr_paciente = &pacienteAtual->pacienteLista;
                            novo->ptr_registo = &registroAtual->registoLista; // Atualizando o ponteiro para o registro
                            novo->prox = head;
                            head = novo;
                        }
                        registroAtual = registroAtual->prox;
                    }
                    pacienteAtual = pacienteAtual->prox;
                }

                // Contar o número de elementos na lista
                int count = 0;
                PacienteTensao *tmp = head;
                while (tmp != NULL) {
                    count++;
                    tmp = tmp->prox;
                }

                // Transferir os elementos para um array para ordenação
                PacienteTensao **array = (PacienteTensao **)malloc(count * sizeof(PacienteTensao *));
                tmp = head;
                for (int i = 0; i < count; i++) {
                    array[i] = tmp;
                    tmp = tmp->prox;
                }

                // Ordenar o array de registros por ordem crescente de tensão máxima para cada paciente
                for (int i = 0; i < count; i++) {
                    // Encontrar o índice do primeiro registro do paciente atual
                    int j = i;
                    while (j < count && array[j]->ptr_paciente->ID == array[i]->ptr_paciente->ID) {
                        j++;
                    }
                    // Ordenar os registros do paciente atual por ordem crescente de tensão máxima
                    qsort(array + i, j - i, sizeof(PacienteTensao *), comparaTensaoMax);
                    i = j - 1; // Atualizar o índice para o próximo paciente
                }

                // Exibir os registros ordenados
                printf("\nPacientes com registros de tensão máxima acima de %d:\n", tensaoMax);
                for (int i = 0; i < count; i++) {
                    if (i == 0 || array[i]->ptr_paciente->ID != array[i-1]->ptr_paciente->ID) {
                        printf("\nInformações do paciente:\n");
                        printf("ID: %d\n", array[i]->ptr_paciente->ID);
                        printf("Nome: %s\n", array[i]->ptr_paciente->nome);
                    }
                    printf("Data do Registro: %s\n", array[i]->ptr_registo->data); // Acessando a data do registro
                    printf("Tensão Máxima: %d\n", array[i]->ptr_registo->t_max); // Acessando a tensão máxima do registro
                    printf("Tensão Mínima: %d\n", array[i]->ptr_registo->t_min); // Acessando a tensão mínima do registro
                }

                // Liberar memória
                while (head != NULL) {
                    PacienteTensao *temp = head;
                    head = head->prox;
                    free(temp);
                }
                free(array);

                break;

            case 6:
                printf("\nDigite o nome do paciente para eliminar: ");
                char nomePacienteEliminar[50];
                lerTexto(nomePacienteEliminar, sizeof(nomePacienteEliminar));
                capitalizarNome(nomePacienteEliminar);
                pListaPaciente pacienteEncontradoEliminar = pesquisaPaciente(plista, nomePacienteEliminar);

                if (pacienteEncontradoEliminar != NULL) {
                    pListaRegisto atual = rlista->prox;
                    pListaRegisto ant = rlista;
                    while (atual != NULL) {
                        if (atual->registoLista.ID->ID == pacienteEncontradoEliminar->pacienteLista.ID) {
                            ant->prox = atual->prox;
                            free(atual);
                            atual = ant->prox;
                        } else {
                            ant = atual;
                            atual = atual->prox;
                        }
                    }
                    salvarRegistros(rlista); // Salva após eliminar registros
                    eliminaPaciente(plista, nomePacienteEliminar);
                    salvarPacientes(plista); // Salva após eliminar paciente
                } else {
                    printf("Paciente não encontrado!\n");
                }
                break;
            default:
                printf("Opção inválida! Por favor, escolha uma opção válida.\n");
        }
    }

    return 0;
}

void fichaPaciente(paciente *ptr_p) {
    ptr_p->ID += 1;
    printf("\nNOVO PACIENTE:\nID: %d\n", ptr_p->ID);

    printf("\nNome: ");
    lerTexto(ptr_p->nome, sizeof(ptr_p->nome));
    capitalizarNome(ptr_p->nome); // Capitaliza o nome
    while (!valida_nome(ptr_p->nome)) {
        printf("Nome inválido. Por favor, insira um nome válido: ");
        lerTexto(ptr_p->nome, sizeof(ptr_p->nome));
        capitalizarNome(ptr_p->nome);
    }

    printf("\nData de Nascimento (dd/mm/aaaa): ");
    lerTexto(ptr_p->data, sizeof(ptr_p->data));
    while (!valida_data(ptr_p->data)) {
        printf("Data inválida. Por favor, insira uma data válida (dd/mm/aaaa): ");
        lerTexto(ptr_p->data, sizeof(ptr_p->data));
    }

    printf("\nCartão de Cidadão (xxxxxxxx-x-ZXx): ");
    lerTexto(ptr_p->CC, sizeof(ptr_p->CC));
    while (!valida_CC(ptr_p->CC)) {
        printf("Cartão de Cidadão inválido! Por favor, insira um CC válido: ");
        lerTexto(ptr_p->CC, sizeof(ptr_p->CC));
    }

    printf("\nNúmero de Telefone (9xxxxxxxx): +351 ");
    ptr_p->telefone = lerInteiro();
    while (!valida_telefone(&(ptr_p->telefone))) {
        printf("Número de telefone inválido. Insira um número válido: +351 ");
        ptr_p->telefone = lerInteiro();
    }

    printf("\nEmail: ");
    lerTexto(ptr_p->email, sizeof(ptr_p->email));
    while (!valida_email(ptr_p->email)) {
        printf("Email inválido. Insira um email válido: ");
        lerTexto(ptr_p->email, sizeof(ptr_p->email));
    }

    printf("\nNOVO PACIENTE ADICIONADO!\n");
}

void fichaRegisto(paciente *ptr_p, registo *ptr_r) {
    ptr_r->ID = ptr_p;
    printf("\nNOVO REGISTO PARA O PACIENTE:\nID: %d\n", ptr_p->ID);

    printf("\nData do Registo (dd/mm/aaaa): ");
    lerTexto(ptr_r->data, sizeof(ptr_r->data));
    while (!valida_data(ptr_r->data)) {
        printf("Data inválida. Por favor, insira uma data válida (dd/mm/aaaa): ");
        lerTexto(ptr_r->data, sizeof(ptr_r->data));
    }

    printf("\nTensão Máxima: ");
    ptr_r->t_max = lerInteiro();
    while (!valida_tensao_maxima(&(ptr_r->t_max))) {
        printf("Tensão máxima inválida. Insira uma tensão máxima válida: ");
        ptr_r->t_max = lerInteiro();
    }

    printf("\nTensão Mínima: ");
    ptr_r->t_min = lerInteiro();
    while ((!valida_tensao_minima(&(ptr_r->t_min))|| !validaTensoes(&(ptr_r->t_max),&(ptr_r->t_min)))) {
        printf("Tensão mínima inválida. Insira uma tensão mínima válida: ");
        ptr_r->t_min = lerInteiro();
    }

    printf("\nPeso: ");
    ptr_r->peso = lerReal();
    while (!valida_peso(&(ptr_r->peso))) {
        printf("Peso inválido. Insira um peso válido: ");
        ptr_r->peso = lerReal();
    }

    printf("\nAltura (cm): ");
    ptr_r->altura = lerInteiro();
    while (!valida_altura(&(ptr_r->altura))) {
        printf("Altura inválida. Insira uma altura válida (cm): ");
        ptr_r->altura = lerInteiro();
    }

    printf("\nNOVO REGISTO ADICIONADO!\n");
}
