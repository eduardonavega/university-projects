import java.util.Arrays;
import java.util.Random;

public class Conjuntos {

    // Função para criar um array com valores únicos e repetidos, e com ordenação
    public static int[] createArray(int size, double uniquePercentage, int order) {
        if (uniquePercentage < 0 || uniquePercentage > 1) {
            throw new IllegalArgumentException("unique_percentage deve estar entre 0 e 1.");
        }

        // Inicializa o gerador de números aleatórios (sem semente, usando o comportamento padrão)
        Random random = new Random();

        // Calcular o número de valores únicos e repetidos
        int uniqueValues = (int) (size * uniquePercentage);
        int[] uniquePart = new int[uniqueValues];
        for (int i = 0; i < uniqueValues; i++) {
            uniquePart[i] = i;
        }

        // Calcular a quantidade de repetidos, automaticamente baseado na percentagem de valores únicos
        int numRepeated = size - uniqueValues;  // Os valores repetidos são o complemento dos únicos
        int[] repeatedPart = new int[numRepeated];
        for (int i = 0; i < numRepeated; i++) {
            repeatedPart[i] = uniquePart[random.nextInt(uniquePart.length)];
        }

        // Preencher o array final
        int[] array = new int[size];
        System.arraycopy(uniquePart, 0, array, 0, uniqueValues);
        System.arraycopy(repeatedPart, 0, array, uniqueValues, numRepeated);

        // Embaralhar os elementos para gerar os conjuntos aleatórios ou ordenados
        if (order == 1) {
            Arrays.sort(array);  // Ordenação crescente
        } else if (order == -1) {
            Arrays.sort(array);  // Ordenação crescente e depois invertida
            for (int i = 0; i < array.length / 2; i++) {
                int temp = array[i];
                array[i] = array[array.length - 1 - i];
                array[array.length - 1 - i] = temp;
            }
        } else if (order == 0) {
            for (int i = array.length - 1; i > 0; i--) {
                int j = random.nextInt(i + 1);
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        } else {
            throw new IllegalArgumentException("order deve ser 1 (crescente), -1 (decrescente) ou 0 (aleatório).");
        }

        return array;
    }
}
