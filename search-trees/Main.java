public class Main {

    public static void main(String[] args) {
        // Definir os parâmetros para os conjuntos
        int sizeBin = args.length > 0 ? Integer.parseInt(args[0]) : 100000;   // Tamanho para a Árvore Binária de Pesquisa (BST)
        int sizeOutras = args.length > 1 ? Integer.parseInt(args[1]) : 1000000; // Tamanho para as outras árvores (AVL, Red-Black, Treap)

        // Gerar os conjuntos A, B, C, D para a Árvore Binária (BST)
        int[] conjuntoA = Conjuntos.createArray(sizeBin, 0.95, 1);  // Crescente com 5% repetido
        int[] conjuntoB = Conjuntos.createArray(sizeBin, 0.95, -1);  // Decrescente com 5% repetido
        int[] conjuntoC = Conjuntos.createArray(sizeBin, 0.95, 0);   // Aleatório com 5% repetido
        int[] conjuntoD = Conjuntos.createArray(sizeBin, 0.1, 0);    // Aleatório com 90% repetido

        // Gerar os conjuntos A, B, C, D para as outras Árvores (AVL, Red-Black, Treap) com tamanho sizeOutras
        int[] conjuntoAOutras = Conjuntos.createArray(sizeOutras, 0.95, 1);  // Crescente com 5% repetido
        int[] conjuntoBOutras = Conjuntos.createArray(sizeOutras, 0.95, -1);  // Decrescente com 5% repetido
        int[] conjuntoCOutras = Conjuntos.createArray(sizeOutras, 0.95, 0);   // Aleatório com 5% repetido
        int[] conjuntoDOutras = Conjuntos.createArray(sizeOutras, 0.1, 0);    // Aleatório com 90% repetido

        // Colocar os conjuntos em arrays para percorrer com o for
        int[][] conjuntosBin = {conjuntoA, conjuntoB, conjuntoC, conjuntoD};  // Para BST
        int[][] conjuntosOutras = {conjuntoAOutras, conjuntoBOutras, conjuntoCOutras, conjuntoDOutras};  // Para AVL, Red-Black e Treap

        int repeticoes = args.length > 2 ? Integer.parseInt(args[2]) : 4;

        // Experiência repetida 4 vezes
        for (int experiencia = 1; experiencia <= repeticoes; experiencia++) {
            System.out.println("\nExperiência " + experiencia + ":");

            // Testando a Árvore Binária de Pesquisa (BST)
            System.out.println("\nÁrvore Binária:");
            for (int i = 0; i < conjuntosBin.length; i++) {
                System.out.print("Conjunto " + (char) ('A' + i) + ": ");
                Tarefa1.testeBin(conjuntosBin[i]);  // Passa o conjunto atual para o teste
            }

            // Testando a Árvore AVL
            System.out.println("\nÁrvore AVL:");
            for (int i = 0; i < conjuntosOutras.length; i++) {
                System.out.print("Conjunto " + (char) ('A' + i) + ": ");
                Tarefa2.testeAVL(conjuntosOutras[i]);  // Passa o conjunto atual para o teste
            }

            // Testando a Árvore Red-Black
            System.out.println("\nÁrvore Red-Black:");
            for (int i = 0; i < conjuntosOutras.length; i++) {
                System.out.print("Conjunto " + (char) ('A' + i) + ": ");
                Tarefa3.testeVP(conjuntosOutras[i]);  // Passa o conjunto atual para o teste
            }

            // Testando a Árvore Treap
            System.out.println("\nÁrvore TREAP:");
            for (int i = 0; i < conjuntosOutras.length; i++) {
                System.out.print("Conjunto " + (char) ('A' + i) + ": ");
                Tarefa4.testeTREAP(conjuntosOutras[i]);  // Passa o conjunto atual para o teste
            }
        }
    }
}
