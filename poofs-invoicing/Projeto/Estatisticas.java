package Projeto;

import java.text.DecimalFormat;

/**
 * Classe responsável por calcular e exibir as estatísticas financeiras da aplicação,
 * incluindo o número de faturas, número de produtos e os totais sem IVA, com IVA e do IVA de todas as faturas.
 */
public class Estatisticas {

    /**
     * Método para calcular o número total de faturas registradas.
     *
     * @return O número total de faturas.
     */
    public static int calcularNumeroFaturas() {
        return GereFicheiro.getFaturas().size();
    }

    /**
     * Método para calcular o número total de produtos vendidos em todas as faturas.
     * Soma as quantidades de cada produto de todas as faturas.
     *
     * @return O número total de produtos vendidos.
     */
    public static int calcularNumeroProdutos() {
        int numeroProdutos = 0;
        for (Fatura fatura : GereFicheiro.getFaturas()) {
            for (Produto produto : fatura.getProdutos()) {
                numeroProdutos += produto.getQuantidade();
            }
        }
        return numeroProdutos;
    }

    /**
     * Método para calcular o total sem IVA de todas as faturas.
     * Soma os valores sem IVA de cada fatura, subtraindo o valor do IVA.
     *
     * @return O valor total sem IVA de todas as faturas.
     */
    public static double calcularTotalSemIVA() {
        double totalSemIVA = 0.0;
        for (Fatura fatura : GereFicheiro.getFaturas()) {
            totalSemIVA += GereIVA.calcularTotalFatura(fatura) - calcularTotalIVA(fatura);
        }
        return totalSemIVA;
    }

    /**
     * Método para calcular o total do IVA de todas as faturas.
     * Soma os valores do IVA de cada fatura.
     *
     * @return O valor total do IVA de todas as faturas.
     */
    public static double calcularTotalIVA() {
        double totalIVA = 0.0;
        for (Fatura fatura : GereFicheiro.getFaturas()) {
            totalIVA += calcularTotalIVA(fatura);
        }
        return totalIVA;
    }

    /**
     * Método para calcular o total do IVA de uma fatura específica.
     * Calcula o valor do IVA com base nos produtos da fatura.
     *
     * @param fatura A fatura para a qual o total do IVA será calculado.
     * @return O valor do IVA da fatura.
     */
    public static double calcularTotalIVA(Fatura fatura) {
        return GereIVA.calcularIVAFatura(fatura);
    }

    /**
     * Método para calcular o total com IVA de todas as faturas.
     * Soma os valores totais com IVA de todas as faturas.
     *
     * @return O valor total com IVA de todas as faturas.
     */
    public static double calcularTotalComIVA() {
        double totalComIVA = 0.0;
        for (Fatura fatura : GereFicheiro.getFaturas()) {
            totalComIVA += GereIVA.calcularTotalFatura(fatura);
        }
        return totalComIVA;
    }

    /**
     * Método auxiliar para formatar os valores monetários.
     * Utiliza a classe DecimalFormat para formatar os valores em formato monetário.
     *
     * @param valor O valor a ser formatado.
     * @return O valor formatado como string.
     */
    private static String formatarValor(double valor) {
        DecimalFormat df = new DecimalFormat("###,##0.00");
        return df.format(valor);
    }

    /**
     * Método para exibir as estatísticas detalhadas.
     * Exibe o número total de faturas, o número total de produtos, o valor total sem IVA,
     * o valor total do IVA e o valor total com IVA.
     * Também exibe os detalhes de cada fatura individualmente, com seus respectivos totais.
     */
    public static void exibirEstatisticas() {
        System.out.println("\n### Estatísticas ###");
        System.out.println("======================================");
        System.out.println("Número de faturas: " + calcularNumeroFaturas());
        System.out.println("Número de produtos: " + calcularNumeroProdutos());
        System.out.println("Valor total sem IVA: " + formatarValor(calcularTotalSemIVA()) + " €");
        System.out.println("Valor total do IVA: " + formatarValor(calcularTotalIVA()) + " €");
        System.out.println("Valor total com IVA: " + formatarValor(calcularTotalComIVA()) + " €");
        System.out.println("======================================");

        // Exibir os detalhes de cada fatura individualmente
        for (Fatura fatura : GereFicheiro.getFaturas()) {
            if (fatura != null) {
                double totalFaturaSemIVA = GereIVA.calcularTotalFatura(fatura) - calcularTotalIVA(fatura);
                double totalFaturaIVA = calcularTotalIVA(fatura);
                double totalFaturaComIVA = GereIVA.calcularTotalFatura(fatura);

                System.out.println("\nFatura Número: " + fatura.getNumero());
                System.out.println("--------------------------------------");
                System.out.println("Total Sem IVA: " + formatarValor(totalFaturaSemIVA) + " €");
                System.out.println("Total IVA: " + formatarValor(totalFaturaIVA) + " €");
                System.out.println("Total Com IVA: " + formatarValor(totalFaturaComIVA) + " €");
                System.out.println("--------------------------------------");
            }
        }
    }
}
