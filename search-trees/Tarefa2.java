public class Tarefa2 {

    // Classe interna que representa um nodo da Árvore AVL
    static class No {
        int chave;
        No esquerda, direita;
        int altura;

        No(int chave) {
            this.chave = chave;
            this.altura = 1; // Inicialmente, a altura de um novo nó é 1
        }
    }

    // Classe que representa a Árvore AVL
    static class AVLTree {
        No raiz;
        long rotacoes;

        public AVLTree() {
            raiz = null;
            rotacoes = 0;
        }

        // Função para obter a altura de um nó
        int altura(No no) {
            if (no == null) {
                return 0;
            }
            return no.altura;
        }

        // Função para obter o fator de balanceamento de um nó
        int fatorDeBalanceamento(No no) {
            if (no == null) {
                return 0;
            }
            return altura(no.esquerda) - altura(no.direita);
        }

        // Rotação simples à direita
        No rotacaoDireita(No y) {
            No x = y.esquerda;
            No T2 = x.direita;

            // Realiza a rotação
            x.direita = y;
            y.esquerda = T2;

            // Atualiza as alturas
            y.altura = Math.max(altura(y.esquerda), altura(y.direita)) + 1;
            x.altura = Math.max(altura(x.esquerda), altura(x.direita)) + 1;

            rotacoes++;
            return x; // Novo nó raiz
        }

        // Rotação simples à esquerda
        No rotacaoEsquerda(No x) {
            No y = x.direita;
            No T2 = y.esquerda;

            // Realiza a rotação
            y.esquerda = x;
            x.direita = T2;

            // Atualiza as alturas
            x.altura = Math.max(altura(x.esquerda), altura(x.direita)) + 1;
            y.altura = Math.max(altura(y.esquerda), altura(y.direita)) + 1;
            rotacoes++;
            return y; // Novo nó raiz
        }

        // Rotação dupla à esquerda
        No rotacaoEsquerdaDireita(No no) {
            no.esquerda = rotacaoEsquerda(no.esquerda);
            return rotacaoDireita(no);
        }

        // Rotação dupla à direita
        No rotacaoDireitaEsquerda(No no) {
            no.direita = rotacaoDireita(no.direita);
            return rotacaoEsquerda(no);
        }

        // Função para verificar se a chave já existe na árvore
        boolean existe(No no, int chave) {
            if (no == null) {
                return false;
            }
            if (chave < no.chave) {
                return existe(no.esquerda, chave);
            } else if (chave > no.chave) {
                return existe(no.direita, chave);
            }
            return true; // A chave já existe na árvore
        }

        // Função para inserir um nó na Árvore AVL
        No inserir(No no, int chave) {
            // Passo 1: Inserir a chave na árvore binária de pesquisa
            if (no == null) {
                return new No(chave);
            }

            if (chave < no.chave) {
                no.esquerda = inserir(no.esquerda, chave);
            } else if (chave > no.chave) {
                no.direita = inserir(no.direita, chave);
            } else { // Chave duplicada, não inserir
                return no;
            }

            // Passo 2: Atualizar a altura do nó atual
            no.altura = Math.max(altura(no.esquerda), altura(no.direita)) + 1;

            // Passo 3: Verificar o fator de balanceamento do nó
            int balanceamento = fatorDeBalanceamento(no);

            // Se o nó ficou desbalanceado, então temos 4 casos para tratar

            // Caso 1: Rotação à direita
            if (balanceamento > 1 && chave < no.esquerda.chave) {
                return rotacaoDireita(no);
            }

            // Caso 2: Rotação à esquerda
            if (balanceamento < -1 && chave > no.direita.chave) {
                return rotacaoEsquerda(no);
            }

            // Caso 3: Rotação à esquerda e direita
            if (balanceamento > 1 && chave > no.esquerda.chave) {
                return rotacaoEsquerdaDireita(no);
            }

            // Caso 4: Rotação à direita e esquerda
            if (balanceamento < -1 && chave < no.direita.chave) {
                return rotacaoDireitaEsquerda(no);
            }

            return no; // Retorna o ponteiro (não há necessidade de mudança na árvore)
        }

        // Função para realizar a inserção na árvore AVL
        public void inserir(int chave) {
            if (!existe(raiz, chave)) { // Verifica se a chave já existe
                raiz = inserir(raiz, chave);
            }
        }

    }

    // Método para realizar testes múltiplos
    public static void testeAVL(int[] conjunto) {

            AVLTree arvore = new AVLTree();
            long inicio = System.currentTimeMillis();

            // Inserção das chaves na árvore AVL
            for (int chave : conjunto)
                arvore.inserir(chave);

            long fim = System.currentTimeMillis();
            double tempo = (fim - inicio) / 1000.0;
            // Impressão dos resultados obtidos
            System.out.printf("Tempo inserção AVL (%d chaves): %.3f segundos // ", conjunto.length, tempo);
            System.out.println("Rotações: " + arvore.rotacoes);

    }
}
