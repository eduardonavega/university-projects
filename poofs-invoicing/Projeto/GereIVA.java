package Projeto;

/**
 * Classe responsável pelo cálculo do Imposto sobre o Valor Acrescentado (IVA) de produtos alimentares e farmacêuticos.
 * A classe fornece métodos para calcular a taxa de IVA com base no tipo de produto (alimentar ou farmacêutico),
 * sua localização (Continente, Madeira, Açores) e outras condições específicas, como certificações, categoria do produto e prescrição médica.
 */
public class GereIVA {

    /**
     * Função para calcular o IVA de um produto genérico (pode ser de ambos os tipos: produto alimentar ou farmacêutico).
     * Aplica diferentes regras de cálculo para produtos alimentares e farmacêuticos com base em suas propriedades e localização.
     *
     * @param produto O produto sobre o qual o IVA será calculado.
     * @param localizacao A localização do cliente (Continente, Madeira ou Açores).
     * @return O valor do IVA calculado para o produto.
     * @throws IllegalArgumentException Se o tipo de produto não for suportado.
     */
    public double calcularIVAProduto(Produto produto, String localizacao) {
        double valorIVA;

        // Calcula o IVA para produtos alimentares
        if (produto instanceof ProdutoAlimentar) {
            ProdutoAlimentar pAlimentar = (ProdutoAlimentar) produto;
            double taxaBase = calcularIVAlimentar(pAlimentar, localizacao);

            // Aplica redução de 1% para produtos com todas as 4 certificações na taxa reduzida
            if (pAlimentar.possuiCertificacoesCompletas(pAlimentar.getCertificacoes()) && pAlimentar.getTipoTaxa().equals("reduzida")) {
                taxaBase -= 1;
            }

            // Aplica aumento de 1% para produtos da categoria "vinho" na taxa intermediária
            if ("vinho".equalsIgnoreCase(pAlimentar.getCategoria()) && pAlimentar.getTipoTaxa().equals("intermediária")) {
                taxaBase += 1;
            }

            // Calcula o valor do IVA com base na taxa
            valorIVA = pAlimentar.calcularTotalSemIVA() * (taxaBase / 100);

            // Aplica desconto de 10% para produtos biológicos
            if (pAlimentar.isBiologico()) {
                valorIVA *= 0.9;
            }
        }
        // Calcula o IVA para produtos farmacêuticos
        else if (produto instanceof ProdutoFarmacia) {
            ProdutoFarmacia pFarmacia = (ProdutoFarmacia) produto;
            double taxaBase = calcularIVAFarmacia(pFarmacia, localizacao);

            // Redução de 1% para produtos sem prescrição e categoria "animais"
            if (!pFarmacia.isPrescricao() && "animais".equalsIgnoreCase(pFarmacia.getDetalhe())) {
                taxaBase -= 1;
            }

            valorIVA = pFarmacia.calcularTotalSemIVA() * (taxaBase / 100);
        }
        else {
            throw new IllegalArgumentException("Tipo de produto não suportado.");
        }

        return valorIVA;
    }

    /**
     * Função para calcular a taxa de IVA para produtos alimentares com base na localização e no tipo de taxa.
     *
     * @param produto O produto alimentar para o qual o IVA será calculado.
     * @param localizacao A localização do cliente (Continente, Madeira ou Açores).
     * @return A taxa de IVA aplicável ao produto alimentar.
     */
    protected static double calcularIVAlimentar(ProdutoAlimentar produto, String localizacao) {
        switch (localizacao.toLowerCase()) {
            case "madeira":
                return calcularTaxaPorTipo(produto.getTipoTaxa(), 5.0, 12.0, 22.0);
            case "açores":
                return calcularTaxaPorTipo(produto.getTipoTaxa(), 4.0, 9.0, 16.0);
            default: // Continente
                return calcularTaxaPorTipo(produto.getTipoTaxa(), 6.0, 13.0, 23.0);
        }
    }

    /**
     * Função auxiliar para calcular a taxa de IVA com base no tipo de taxa do produto.
     *
     * @param tipoTaxa O tipo de taxa do produto ("reduzida", "intermediária", "normal").
     * @param taxaReduzida A taxa de IVA para produtos com taxa reduzida.
     * @param taxaIntermediaria A taxa de IVA para produtos com taxa intermediária.
     * @param taxaNormal A taxa de IVA para produtos com taxa normal.
     * @return A taxa de IVA aplicável ao produto, com base no tipo de taxa.
     */
    private static double calcularTaxaPorTipo(String tipoTaxa, double taxaReduzida, double taxaIntermediaria, double taxaNormal) {
        switch (tipoTaxa) {
            case "reduzida":
                return taxaReduzida;
            case "intermediária":
                return taxaIntermediaria;
            default:
                return taxaNormal; // Caso seja tipo normal
        }
    }
    /**
     * Método para calcular o total de uma fatura.
     *
     * @param fatura A fatura para a qual será calculado o total.
     * @return O total da fatura, incluindo o valor do IVA.
     */

    public static double calcularTotalFatura(Fatura fatura) {
        double[] totais = calcularTotais(fatura);
        // Calcular o preço total com IVA
        return totais[0] + totais[1];
    }

    private static double[] calcularTotais(Fatura fatura) {
        double totalSemIVA = 0.0;
        double totalIVA = 0.0;

        GereIVA gereIVA = new GereIVA(); // Criando uma instância de GereIVA

        // Percorrer todos os produtos da fatura
        for (Produto produto : fatura.getProdutos()) {
            // Calcular o preço sem IVA
            double precoSemIVA = produto.getValorUnitario() * produto.getQuantidade();

            // Calcular o IVA usando o método da classe GereIVA
            double iva = gereIVA.calcularIVAProduto(produto, fatura.getCliente().getLocalizacao());

            // Acumular os totais
            totalSemIVA += precoSemIVA;
            totalIVA += iva;
        }

        return new double[]{totalSemIVA, totalIVA};
    }

    public static double calcularIVAFatura(Fatura fatura) {
        return calcularTotais(fatura)[1];
    }

    public static void imprimirTotais(Fatura fatura) {
        double[] totais = calcularTotais(fatura);
        System.out.printf("Total Sem IVA: %.2f €%n", totais[0]);
        System.out.printf("Total IVA: %.2f €%n", totais[1]);
        System.out.printf("Total Com IVA: %.2f €%n", totais[0] + totais[1]);
    }

    /**
     * Função para calcular a taxa de IVA para produtos farmacêuticos com base na localização e prescrição médica.
     *
     * @param produto O produto farmacêutico para o qual o IVA será calculado.
     * @param localizacao A localização do cliente (Continente, Madeira ou Açores).
     * @return A taxa de IVA aplicável ao produto farmacêutico.
     */
    protected static double calcularIVAFarmacia(ProdutoFarmacia produto, String localizacao) {
        if (produto.isPrescricao()) {
            switch (localizacao.toLowerCase()) {
                case "açores":
                    return 4.0; // Taxa para produtos com prescrição nos Açores
                case "madeira":
                    return 5.0; // Taxa para produtos com prescrição na Madeira
                default:
                    return 6.0; // Taxa para produtos com prescrição no Continente
            }
        }

        switch (localizacao.toLowerCase()) {
            case "madeira":
                return 22.0; // Taxa para produtos sem prescrição na Madeira
            case "açores":
                return 16.0; // Taxa para produtos sem prescrição nos Açores
            default: // Continente
                return 23.0; // Taxa para produtos sem prescrição no continente
        }
    }
}
