import java.util.LinkedList;
import java.util.Queue;

public class Tarefa1 {

    // Classe interna que representa um no da BST
    static class No {
        int chave;
        No esquerda, direita;

        No(int chave) {
            this.chave = chave;
            esquerda = direita = null;
        }
    }

    // Classe que representa a inserção por nível
    static class BinTree {
        No raiz;

        public BinTree() {
            raiz = null;
        }

        // Verificação de duplicadas antes da inserção
        boolean existe(int chave) {
            // Fila para buscar a chave na árvore
            Queue<No> fila = new LinkedList<>();
            fila.add(raiz);

            while (!fila.isEmpty()) {
                No temp = fila.poll();

                if (temp.chave == chave) {
                    return true; // A chave já existe
                }

                if (temp.esquerda != null) {
                    fila.add(temp.esquerda);
                }
                if (temp.direita != null) {
                    fila.add(temp.direita);
                }
            }
            return false; // A chave não existe na árvore
        }

        // Inserção por nível com verificação de duplicadas
        void insert(int chave) {
            // Se a árvore estiver vazia, o novo nó é a raiz
            if (raiz == null) {
                raiz = new No(chave);
                return;
            }

            // Verificar se a chave já existe
            if (existe(chave)) {
                return; // Não inserir a chave duplicada
            }

            // Fila para realizar a inserção por nível
            Queue<No> fila = new LinkedList<>();
            fila.add(raiz);

            while (!fila.isEmpty()) {
                No temp = fila.poll();

                // Verificar se a posição à esquerda está vazia
                if (temp.esquerda == null) {
                    temp.esquerda = new No(chave);
                    return;
                } else {
                    fila.add(temp.esquerda);
                }

                // Verificar se a posição à direita está vazia
                if (temp.direita == null) {
                    temp.direita = new No(chave);
                    return;
                } else {
                    fila.add(temp.direita);
                }
            }
        }
    }

    // Método para realizar testes múltiplos
    public static void testeBin(int[] conjunto) {

            BinTree arvore = new BinTree();
            long inicio = System.currentTimeMillis();

            // Inserção das chaves na árvore
            for (int chave : conjunto)
                arvore.insert(chave);

            long fim = System.currentTimeMillis();

            double tempo = (fim - inicio) / 1000.0;
            // Impressão dos resultados obtidos
            System.out.printf("Tempo inserção Binária (%d chaves): %.3f segundos\n", conjunto.length, tempo);


    }
}
