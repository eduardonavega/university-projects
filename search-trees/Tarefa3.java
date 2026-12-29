public class Tarefa3 {

    // Definir as cores para os nós
    public enum Cor {
        VERMELHO, PRETO
    }

    // Classe interna que representa um nodo da Árvore Red-Black
    static class No {
        int chave;
        No esquerda, direita, pai;
        Cor cor;


        No(int chave) {
            this.chave = chave;
            this.esquerda = this.direita = this.pai = null;
            this.cor = Cor.VERMELHO;  // Novo nó é sempre vermelho
        }
    }

    // Classe que representa a Árvore Red-Black
    static class VPTree {
        No raiz;
        long rotacoes;

        public VPTree() {
            raiz = null;
            rotacoes = 0;
        }

        // Método de inserção na árvore Red-Black
        void insert(int chave) {
            // Verificar se a chave já existe na árvore
            if (existe(chave)) {
                return;  // Não insere a chave duplicada
            }

            No novoNo = new No(chave);

            if (raiz == null) {
                raiz = novoNo;
                raiz.cor = Cor.PRETO;  // A raiz sempre é preta
                return;
            }

            // Inserção em uma árvore binária de pesquisa comum
            No temp = raiz;
            while (true) {
                if (chave < temp.chave) {
                    if (temp.esquerda == null) {
                        temp.esquerda = novoNo;
                        novoNo.pai = temp;
                        break;
                    }
                    temp = temp.esquerda;
                } else if (chave > temp.chave) {
                    if (temp.direita == null) {
                        temp.direita = novoNo;
                        novoNo.pai = temp;
                        break;
                    }
                    temp = temp.direita;
                } else {
                    // A chave já existe na árvore, então não inserimos
                    return;  // Duplicata, não faz nada
                }
            }

            // Corrigir as propriedades da árvore após a inserção
            corrigirInsercao(novoNo);
        }

        // Método que verifica se a chave já existe na árvore
        private boolean existe(int chave) {
            No temp = raiz;
            while (temp != null) {
                if (chave < temp.chave) {
                    temp = temp.esquerda;
                } else if (chave > temp.chave) {
                    temp = temp.direita;
                } else {
                    return true;  // A chave já existe
                }
            }
            return false;  // A chave não existe
        }

        // Método que corrige as propriedades da árvore Red-Black após a inserção
        private void corrigirInsercao(No no) {
            while (no != raiz && no.pai.cor == Cor.VERMELHO) {
                if (no.pai == no.pai.pai.esquerda) {
                    No tio = no.pai.pai.direita;

                    if (tio != null && tio.cor == Cor.VERMELHO) {
                        // Caso 1: O tio é vermelho, faz a recoloração
                        no.pai.cor = Cor.PRETO;
                        tio.cor = Cor.PRETO;
                        no.pai.pai.cor = Cor.VERMELHO;
                        no = no.pai.pai;  // Subir para o avô
                    } else {
                        // Caso 2 e 3: O tio é preto, fazemos rotações
                        if (no == no.pai.direita) {
                            no = no.pai;
                            rotacaoEsquerda(no);  // Rotações à esquerda
                        }
                        no.pai.cor = Cor.PRETO;
                        no.pai.pai.cor = Cor.VERMELHO;
                        rotacaoDireita(no.pai.pai);  // Rotações à direita
                    }
                } else {
                    No tio = no.pai.pai.esquerda;

                    if (tio != null && tio.cor == Cor.VERMELHO) {
                        // Caso 1: O tio é vermelho, faz a recoloração
                        no.pai.cor = Cor.PRETO;
                        tio.cor = Cor.PRETO;
                        no.pai.pai.cor = Cor.VERMELHO;
                        no = no.pai.pai;  // Subir para o avô
                    } else {
                        // Caso 2 e 3: O tio é preto, fazemos rotações
                        if (no == no.pai.esquerda) {
                            no = no.pai;
                            rotacaoDireita(no);  // Rotações à direita
                        }
                        no.pai.cor = Cor.PRETO;
                        no.pai.pai.cor = Cor.VERMELHO;
                        rotacaoEsquerda(no.pai.pai);  // Rotações à esquerda
                    }
                }
            }
            raiz.cor = Cor.PRETO;  // A raiz sempre deve ser preta
        }

        // Método de rotação à esquerda
        private void rotacaoEsquerda(No x) {
            No y = x.direita;
            x.direita = y.esquerda;
            if (y.esquerda != null) {
                y.esquerda.pai = x;
            }
            y.pai = x.pai;
            if (x.pai == null) {
                raiz = y;
            } else if (x == x.pai.esquerda) {
                x.pai.esquerda = y;
            } else {
                x.pai.direita = y;
            }
            y.esquerda = x;
            x.pai = y;
            rotacoes++;
        }

        // Método de rotação à direita
        private void rotacaoDireita(No y) {
            No x = y.esquerda;
            y.esquerda = x.direita;
            if (x.direita != null) {
                x.direita.pai = y;
            }
            x.pai = y.pai;
            if (y.pai == null) {
                raiz = x;
            } else if (y == y.pai.direita) {
                y.pai.direita = x;
            } else {
                y.pai.esquerda = x;
            }
            x.direita = y;
            y.pai = x;
            rotacoes++;
        }
    }

    // Método para realizar testes múltiplos
    public static void testeVP (int[] conjunto) {

            VPTree arvore = new VPTree();
            long inicio = System.currentTimeMillis();

            // Inserção das chaves na árvore
            for (int chave : conjunto)
                arvore.insert(chave);

            long fim = System.currentTimeMillis();

            double tempo = (fim - inicio) / 1000.0;  // Convertendo para segundos
            System.out.printf("Tempo inserção VP (%d chaves): %.3f segundos // ", conjunto.length, tempo);
        System.out.println("Rotações: " + arvore.rotacoes);

    }
}
