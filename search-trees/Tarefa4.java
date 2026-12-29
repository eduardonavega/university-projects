import java.util.Random;
import java.util.Collections;
import java.util.List;
import java.util.ArrayList;

public class Tarefa4 {

    // Classe interna que representa um nodo da Árvore Treap
    static class No {
        int chave;
        int prioridade;
        No esquerda, direita, pai;

        No(int chave, int prioridade) {
            this.chave = chave;
            this.prioridade = prioridade;
            this.esquerda = this.direita = this.pai = null;
        }
    }

    // Classe que representa a Árvore Treap
    static class TREAPTree {
        No raiz;
        long rotacoes;

        public TREAPTree() {
            raiz = null;
            rotacoes = 0;
        }

        // Método de inserção na Treap
        void insert(int chave, int prioridade) {
            No novoNo = new No(chave, prioridade);

            if (raiz == null) {
                raiz = novoNo;
                return;
            }

            // Inserção em uma árvore binária de pesquisa comum (BST)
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
                    return;  // A chave já existe, não insere
                }
            }

            // Corrigir a propriedade da heap (rotação) após a inserção
            corrigirInsercao(novoNo);
        }

        // Método que corrige a propriedade da heap após a inserção
        private void corrigirInsercao(No no) {
            while (no != raiz && no.pai != null && no.prioridade > no.pai.prioridade) {
                if (no == no.pai.esquerda) {
                    rotacaoDireita(no.pai);
                } else {
                    rotacaoEsquerda(no.pai);
                }
            }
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
    public static void testeTREAP(int[] conjunto) {
        // Gerar as prioridades únicas para os nós
        List<Integer> prioridades = new ArrayList<>();
        for (int i = 0; i < conjunto.length; i++) {
            prioridades.add(i);  // Prioridades de 0 até n-1
        }
        Collections.shuffle(prioridades);  // Embaralhar as prioridades para distribuição aleatória

        TREAPTree arvore = new TREAPTree();
        long inicio = System.currentTimeMillis();

        // Inserção das chaves na árvore com prioridades únicas
        for (int i = 0; i < conjunto.length; i++) {
            arvore.insert(conjunto[i], prioridades.get(i));  // Passa chave e prioridade para a inserção
        }

        long fim = System.currentTimeMillis();

        // Impressão dos resultados obtidos
        double tempo = (fim - inicio) / 1000.0;  // Convertendo para segundos
        System.out.printf("Tempo inserção TREAP (%d chaves): %.3f segundos // ", conjunto.length, tempo);
        System.out.println("Rotações: " + arvore.rotacoes);
    }
}
