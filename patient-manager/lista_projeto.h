#ifndef PROJETO_H
#define PROJETO_H

typedef struct paciente {
    int ID;
    char nome[50];
    char data[50];
    char CC[50];
    int telefone;
    char email[50];
} paciente;

typedef struct registo {
    paciente *ID;
    char data[50];
    int t_max;
    int t_min;
    double peso; 
    int altura; 
} registo;

// Estrutura para nó da lista de pacientes
typedef struct noListaPaciente {
    struct paciente pacienteLista;
    struct noListaPaciente *prox;
} noListaPaciente;

// Estrutura para nó da lista de registros
typedef struct noListaRegisto {
    struct registo registoLista;
    struct noListaRegisto *prox;
} noListaRegisto;

typedef noListaPaciente *pListaPaciente;
typedef noListaRegisto *pListaRegisto;

pListaPaciente criaPaciente();
pListaRegisto criaRegisto();

int vaziaPaciente(pListaPaciente lista);
int vaziaRegisto(pListaRegisto lista);

pListaPaciente destroiPaciente(pListaPaciente lista);
pListaRegisto destroiRegisto(pListaRegisto lista);

void procuraPaciente(pListaPaciente lista, char *chave, pListaPaciente *ant, pListaPaciente *atual);
void procuraRegisto(pListaRegisto lista, char *chave, pListaRegisto *ant, pListaRegisto *atual);

void eliminaPaciente(pListaPaciente lista, char *chave);
void eliminaRegisto(pListaRegisto lista, char *chave);

void inserePaciente(pListaPaciente lista, struct paciente p1);
void insereRegisto(pListaRegisto lista, struct registo r1);

pListaPaciente pesquisaPaciente(pListaPaciente lista, char *chave);
pListaRegisto pesquisaRegisto(pListaRegisto lista, char *chave);

void imprimePaciente(pListaPaciente lista);
void imprimeRegisto(pListaRegisto lista);

typedef struct PacienteTensao {
    paciente *ptr_paciente;
    registo *ptr_registo;
    struct PacienteTensao *prox;
} PacienteTensao;

int comparaTensaoMax(const void *a, const void *b);

void carregarPacientes(pListaPaciente plista);
void carregarRegistros(pListaRegisto plista, pListaPaciente plistaPacientes);
void salvarPacientes(pListaPaciente plista);
void salvarRegistros(pListaRegisto rlista);

int valida_nome (char *nome);
int valida_data (char *data);
int valida_CC (char *CC);
int valida_telefone(int *telefone);
int valida_email (char *email);
int validaTensoes(int *tensaoMaxima, int *tensaoMinima);
int valida_peso (double *peso);
int valida_tensao_minima (int *tensao_min);
int valida_tensao_maxima (int *tensao_max);
int valida_altura (int *altura);

#endif