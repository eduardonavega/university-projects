#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include "lista_projeto.h"

// Função para criar uma nova lista de pacientes
pListaPaciente criaPaciente() {
    pListaPaciente aux;
    struct paciente p1 = {0, "", "", "", 0, ""};
    aux = (pListaPaciente) malloc(sizeof(noListaPaciente));
    if (aux != NULL) {
        aux->pacienteLista = p1;
        aux->prox = NULL;
    }
    return aux;
}

// Função para criar uma nova lista de registros
pListaRegisto criaRegisto() {
    pListaRegisto aux;
    struct registo r1 = {NULL, "", 0, 0, 0.0, 0};
    aux = (pListaRegisto) malloc(sizeof(noListaRegisto));
    if (aux != NULL) {
        aux->registoLista = r1;
        aux->prox = NULL;
    }
    return aux;
}

// Função para verificar se a lista de pacientes está vazia
int vaziaPaciente(pListaPaciente lista) {
    return (lista->prox == NULL);
}

// Função para verificar se a lista de registros está vazia
int vaziaRegisto(pListaRegisto lista) {
    return (lista->prox == NULL);
}

// Função para destruir a lista de pacientes
pListaPaciente destroiPaciente(pListaPaciente lista) {
    pListaPaciente temp_ptr;
    while (!vaziaPaciente(lista)) {
        temp_ptr = lista;
        lista = lista->prox;
        free(temp_ptr);
    }
    free(lista);
    return NULL;
}

// Função para destruir a lista de registros
pListaRegisto destroiRegisto(pListaRegisto lista) {
    pListaRegisto temp_ptr;
    while (!vaziaRegisto(lista)) {
        temp_ptr = lista;
        lista = lista->prox;
        free(temp_ptr);
    }
    free(lista);
    return NULL;
}

// Função para procurar um paciente na lista
void procuraPaciente(pListaPaciente lista, char *chave, pListaPaciente *ant, pListaPaciente *atual) {
    *ant = lista; *atual = lista->prox;
    while ((*atual) != NULL && strcmp((*atual)->pacienteLista.nome, chave) < 0) {
        *ant = *atual;
        *atual = (*atual)->prox;
    }
    if ((*atual) != NULL && strcmp((*atual)->pacienteLista.nome, chave) != 0) {
        *atual = NULL;
    }
}

// Função para procurar um registro na lista
void procuraRegisto(pListaRegisto lista, char *chave, pListaRegisto *ant, pListaRegisto *atual) {
    *ant = lista; *atual = lista->prox;
    while ((*atual) != NULL && strcmp((*atual)->registoLista.ID->nome, chave) < 0) {
        *ant = *atual;
        *atual = (*atual)->prox;
    }
    if ((*atual) != NULL && strcmp((*atual)->registoLista.ID->nome, chave) != 0) {
        *atual = NULL;
    }
}

// Função para eliminar um paciente da lista
void eliminaPaciente(pListaPaciente lista, char *chave) {
    pListaPaciente ant, atual;
    procuraPaciente(lista, chave, &ant, &atual);
    if (atual != NULL) {
        ant->prox = atual->prox;
        free(atual);
        printf("O paciente foi eliminado do sistema!\n");
    }
}

// Função para eliminar um registro da lista
void eliminaRegisto(pListaRegisto lista, char *chave) {
    pListaRegisto ant, atual;
    procuraRegisto(lista, chave, &ant, &atual);
    if (atual != NULL) {
        ant->prox = atual->prox;
        free(atual);

    }
}

// Função para inserir um paciente na lista
void inserePaciente(pListaPaciente lista, struct paciente p1) {
    pListaPaciente no, ant, inutil;
    no = (pListaPaciente) malloc(sizeof(noListaPaciente));
    if (no != NULL) {
        no->pacienteLista = p1;
        procuraPaciente(lista, p1.nome, &ant, &inutil);
        no->prox = ant->prox;
        ant->prox = no;

    }
}

// Função para inserir um registro na lista
void insereRegisto(pListaRegisto lista, struct registo r1) {
    pListaRegisto no, ant, inutil;
    no = (pListaRegisto) malloc(sizeof(noListaRegisto));
    if (no != NULL) {
        no->registoLista = r1;
        procuraRegisto(lista, r1.ID->nome, &ant, &inutil);
        no->prox = ant->prox;
        ant->prox = no;

    }
}

// Função para pesquisar um paciente na lista
pListaPaciente pesquisaPaciente(pListaPaciente lista, char *chave) {
    pListaPaciente ant, atual;
    procuraPaciente(lista, chave, &ant, &atual);
    return (atual);
}

// Função para pesquisar um registro na lista
pListaRegisto pesquisaRegisto(pListaRegisto lista, char *chave) {
    pListaRegisto ant, atual;
    procuraRegisto(lista, chave, &ant, &atual);
    return (atual);
}

// Função para imprimir os pacientes na lista
void imprimePaciente(pListaPaciente lista) {
    pListaPaciente aux = lista->prox;
    while (aux) {
        printf("ID: %d\n", aux->pacienteLista.ID);
        printf("Nome: %s\n", aux->pacienteLista.nome);
        printf("Data de Nascimento: %s\n", aux->pacienteLista.data);
        printf("CC: %s\n", aux->pacienteLista.CC);
        printf("Telefone: +351 %d\n", aux->pacienteLista.telefone);
        printf("Email: %s\n", aux->pacienteLista.email);
        printf("-----------------------------\n");
        aux = aux->prox;
    }
}

// Função para imprimir os registros na lista
void imprimeRegisto(pListaRegisto lista) {
    pListaRegisto aux = lista->prox;
    while (aux) {
        printf("ID: %d\n", aux->registoLista.ID->ID);
        printf("Nome: %s\n", aux->registoLista.ID->nome);
        printf("Data: %s\n", aux->registoLista.data);
        printf("Tensão Máxima: %d\n", aux->registoLista.t_max);
        printf("Tensão Mínima: %d\n", aux->registoLista.t_min);
        printf("Peso: %.2lf kg\n", aux->registoLista.peso);
        printf("Altura: %d cm\n", aux->registoLista.altura);
        printf("-----------------------------\n");
        aux = aux->prox;
    }
}

int comparaTensaoMax(const void *a, const void *b) {
    PacienteTensao *p1 = *(PacienteTensao **)a;
    PacienteTensao *p2 = *(PacienteTensao **)b;
    return p2->ptr_registo->t_max - p1->ptr_registo->t_max;
}


// Função para carregar pacientes do arquivo
void carregarPacientes(pListaPaciente plista) {
    FILE *file = fopen("pacientes.txt", "r");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo de pacientes.\n");
        return;
    }

    struct paciente p1;
    while (fscanf(file, "%d\n", &p1.ID) == 1) {
        fgets(p1.nome, sizeof(p1.nome), file);
        p1.nome[strcspn(p1.nome, "\n")] = '\0';  // Remove newline
        fgets(p1.data, sizeof(p1.data), file);
        p1.data[strcspn(p1.data, "\n")] = '\0';  // Remove newline
        fgets(p1.CC, sizeof(p1.CC), file);
        p1.CC[strcspn(p1.CC, "\n")] = '\0';  // Remove newline
        fscanf(file, "%d\n", &p1.telefone);
        fgets(p1.email, sizeof(p1.email), file);
        p1.email[strcspn(p1.email, "\n")] = '\0';  // Remove newline

        inserePaciente(plista, p1);
    }

    fclose(file);
}

// Função para carregar registros do arquivo
void carregarRegistros(pListaRegisto plista, pListaPaciente plistaPacientes) {
    FILE *file = fopen("registos.txt", "r");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo de registros.\n");
        return;
    }

    struct registo r1;
    int id;
    while (fscanf(file, "%d\n", &id) == 1) {
        // Busca o paciente pelo ID
        pListaPaciente pacienteEncontrado = plistaPacientes->prox;
        while (pacienteEncontrado != NULL && pacienteEncontrado->pacienteLista.ID != id) {
            pacienteEncontrado = pacienteEncontrado->prox;
        }

        if (pacienteEncontrado == NULL) {
            printf("Paciente com ID %d não encontrado.\n", id);
            continue;
        }

        r1.ID = &pacienteEncontrado->pacienteLista;
        fgets(r1.data, sizeof(r1.data), file);
        r1.data[strcspn(r1.data, "\n")] = '\0';  // Remove newline
        fscanf(file, "%d\n", &r1.t_max);
        fscanf(file, "%d\n", &r1.t_min);
        fscanf(file, "%lf\n", &r1.peso);
        fscanf(file, "%d\n", &r1.altura);

        insereRegisto(plista, r1);
    }

    fclose(file);
}


// Função para salvar pacientes no arquivo
void salvarPacientes(pListaPaciente lista) {
    FILE *file = fopen("pacientes.txt", "w");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo de pacientes para escrita.\n");
        return;
    }

    pListaPaciente aux = lista->prox;
    while (aux) {
        fprintf(file, "%d\n", aux->pacienteLista.ID);
        fprintf(file, "%s\n", aux->pacienteLista.nome);
        fprintf(file, "%s\n", aux->pacienteLista.data);
        fprintf(file, "%s\n", aux->pacienteLista.CC);
        fprintf(file, "%d\n", aux->pacienteLista.telefone);
        fprintf(file, "%s\n", aux->pacienteLista.email);
        aux = aux->prox;
    }

    fclose(file);
}

// Função para salvar registros no arquivo
void salvarRegistros(pListaRegisto lista) {
    FILE *file = fopen("registos.txt", "w");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo de registros para escrita.\n");
        return;
    }

    pListaRegisto aux = lista->prox;
    while (aux) {
        fprintf(file, "%d\n", aux->registoLista.ID->ID);
        fprintf(file, "%s\n", aux->registoLista.data);
        fprintf(file, "%d\n", aux->registoLista.t_max);
        fprintf(file, "%d\n", aux->registoLista.t_min);
        fprintf(file, "%.2lf\n", aux->registoLista.peso);
        fprintf(file, "%d\n", aux->registoLista.altura);
        aux = aux->prox;
    }

    fclose(file);
}

// Função para validar a tensão arterial
int validaTensoes(int *tensaoMaxima, int *tensaoMinima) {
    if (*tensaoMaxima < 120 || *tensaoMaxima > 180) {
        printf("Tensão máxima fora do intervalo permitido.\n");
        return 0;
    }
    if (*tensaoMinima < 60 || *tensaoMinima > 120) {
        printf("Tensão mínima fora do intervalo permitido.\n");
        return 0;
    }
    if (*tensaoMaxima <= *tensaoMinima) {
        printf("Tensão máxima deve ser maior que a tensão mínima.\n");
        return 0;
    }
    return 1;
}


void capitalizarNome(char *nome) {
    int i = 0;
    int novoNome = 1;  // Flag para indicar o início de uma nova palavra

    while (nome[i]) {
        if (isspace((unsigned char)nome[i])) {
            novoNome = 1;  // Define flag quando um espaço é encontrado
        } else if (novoNome) {
            nome[i] = toupper((unsigned char)nome[i]);  // Converte para maiúscula
            novoNome = 0;
        } else {
            nome[i] = tolower((unsigned char)nome[i]);  // Converte para minúscula
        }
        i++;
    }
}

//VALIDADORES DOS PACIENTES

int valida_nome (char *nome){
    if (*nome == '\0') return 0;
    char *p = nome;
    while (*p != '\0') {
        if ((unsigned char)*p < 128 && !isalpha((unsigned char)*p) && !isspace((unsigned char)*p)){ // Verifica se não existem caracteres especiais na string
            return 0;
        }
        p++;
    }
    return 1;
}

int valida_data (char *data){
    int dia, mes, ano;
    time_t agora = time(NULL);
    int anoAtual = localtime(&agora)->tm_year + 1900;
    if (sscanf(data, "%d/%d/%d", &dia, &mes, &ano) != 3) {
        return 0; // Falha ao ler três valores numéricos
    }
    // Verifica se o dia, mês e ano estão dentro dos limites razoáveis
    if (dia < 1 || dia > 31 || mes < 1 || mes > 12 || ano < 1900 || ano > anoAtual) {
        return 0;
    }
    // Verifica se o dia está dentro dos limites para cada mês
    if ((mes == 4 || mes == 6 || mes == 9 || mes == 11) && dia > 30) {
        return 0; // Estes meses têm apenas 30 dias
    } else if (mes == 2) {
        // Verifica se é um ano bissexto
        if ((ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0) {
            if (dia > 29) {
                return 0; // Fevereiro tem 29 dias em anos bissextos
            }
        } else {
            if (dia > 28) {
                return 0; // Fevereiro tem 28 dias em anos não bissextos
            }
        }
    }
    return 1; // Data válida
}

int valida_CC (char *CC){
    for (int i = 0; i < 8; i++){ // Verifica se os 8 primeiros carateres são algarismos
        if (!isdigit(CC[i])){
            return 0;
        }
    }
    if (strlen(CC) != 14 || CC[8] != '-' || CC[10] != '-') return 0; // Verifica de os 9º e 11º carateres são '-'
    if (!isdigit(CC[9]) || !isdigit(CC[13])) return 0; // Verifica se o 10º carater é um algarismo
    for (int k = 11; k < 13; k++){
        if (CC[k] != 'X' && CC[k] != 'Y' && CC[k] != 'Z'){ // Verifica se os 10º e 11º digitos são X, Y ou Z
            return 0;
        }
    }
    if (CC[14] != '\0'){ // Verifica se a string tem exatamente 14 carateres
        return 0;
    }
    return 1;
}

int valida_telefone(int *telefone) {
    int max = 999999999;

    // Verifica se o primeiro dígito é o número 9
    if (*telefone / 100000000 != 9) {
        return 0;
    }

    // Verifica se o telefone é menor ou igual ao máximo
    if (*telefone > max) {
        return 0;
    }

    return 1;
}



int valida_email(char *email) {
    // Verificar se email é NULL
    if (email == NULL) {
        return 0;
    }
    // Procurar pelo caractere '@'
    char *arroba = strchr(email, '@');
    if (arroba == NULL) {
        return 0; // Não contém '@'
    }
    // Procurar pelo caractere '.' após o '@'
    char *ponto = strchr(arroba, '.');
    if (ponto == NULL) {
        return 0; // Não contém '.' após o '@'
    }
    // Verificar se '@' não é o primeiro caractere e '.' não é o último
    if (arroba == email || ponto[1] == '\0') {
        return 0;
    }
    return 1;
}

// VALIDADORES DOS REGISTOS

int valida_peso (double *peso){
    if ((*peso > 2.00) && (*peso < 200.00)){
        return 1;
    }
    else return 0;
}

int valida_tensao_minima (int *tensao_min){
    int t_min = 10;
    int t_max = 250;
    if (*tensao_min < t_min || *tensao_min > t_max) return 0;
    return 1;
}

int valida_tensao_maxima (int *tensao_max){
    int t_min = 10;
    int t_max = 250;
    if (*tensao_max < t_min || *tensao_max > t_max) return 0;
    return 1;
}

int valida_altura (int *altura){
    if ((*altura > 40) && (*altura < 250)) return 1;
    else return 0;
}