package Projeto;

import java.util.List;

/**
 * Classe que representa um produto alimentar, incluindo suas informações sobre tipo de taxa, certificações e categoria.
 * Esta classe herda de `Produto` e é especializada para lidar com produtos alimentares que podem ter diferentes taxas de IVA,
 * dependendo de fatores como tipo de taxa (reduzida, intermediária ou normal), se o produto é biológico, e outras características como certificações e categoria.
 */
public class ProdutoAlimentar extends Produto {

    /** Indica se o produto é biológico */
    private boolean biologico;

    /** Tipo de taxa do produto (reduzida, intermediária ou normal) */
    private String tipoTaxa;

    /** Certificações aplicáveis ao produto */
    private List<String> certificacoes;

    /** Categoria do produto alimentar (ex: congelados, enlatados, vinho) */
    private String categoria;

    /**
     * Construtor da classe `ProdutoAlimentar` que inicializa todos os atributos essenciais do produto alimentar.
     *
     * @param codigo Código único do produto.
     * @param nome Nome do produto.
     * @param descricao Descrição do produto.
     * @param quantidade Quantidade disponível do produto.
     * @param valorUnitario Valor unitário do produto (sem IVA).
     * @param biologico Indica se o produto é biológico.
     * @param tipoTaxa Tipo de taxa do produto (reduzida, intermediária ou normal).
     * @param certificacoes Certificações aplicáveis ao produto (máximo 4).
     * @param categoria Categoria do produto alimentar (ex: congelados, enlatados, vinho).
     */
    public ProdutoAlimentar(String codigo, String nome, String descricao, int quantidade, double valorUnitario,
                            boolean biologico, String tipoTaxa, List<String> certificacoes, String categoria) {
        super(codigo, nome, descricao, quantidade, valorUnitario);
        this.biologico = biologico;
        this.tipoTaxa = validarTipoTaxa(tipoTaxa, certificacoes, categoria);
        this.certificacoes = certificacoes != null ? certificacoes : List.of();
        this.categoria = categoria != null ? categoria.toLowerCase() : null;
    }

    /**
     * Verifica se o produto tem todas as certificações necessárias para ser considerado de taxa reduzida.
     *
     * @param certificacoes Lista de certificações do produto.
     * @return `true` se o produto tiver as certificações ISO22000, FSSC22000, HACCP e GMP.
     */
    public boolean possuiCertificacoesCompletas(List<String> certificacoes) {
        return certificacoes.containsAll(List.of("ISO22000", "FSSC22000", "HACCP", "GMP"));
    }

    /**
     * Valida o tipo de taxa do produto, verificando se está dentro dos tipos aceitos (reduzida, intermediária ou normal).
     *
     * @param tipoTaxa Tipo de taxa (reduzida, intermediária, normal).
     * @param certificacoes Lista de certificações do produto.
     * @param categoria Categoria do produto alimentar.
     * @return O tipo de taxa validado.
     * @throws IllegalArgumentException Se o tipo de taxa for inválido ou as certificações não atenderem aos requisitos.
     */
    private String validarTipoTaxa(String tipoTaxa, List<String> certificacoes, String categoria) {
        tipoTaxa = tipoTaxa != null ? tipoTaxa.toLowerCase() : "normal";

        if ("reduzida".equals(tipoTaxa)) {
            if (certificacoes.isEmpty() || certificacoes.size() > 4) {
                throw new IllegalArgumentException("Produtos de taxa reduzida devem ter entre 1 e 4 certificações. Certificações atuais: " + certificacoes);
            }
        } else if ("intermediária".equals(tipoTaxa)) {
            if (categoria == null || !List.of("congelados", "enlatados", "vinho").contains(categoria)) {
                throw new IllegalArgumentException("Produtos de taxa intermediária devem pertencer às categorias: congelados, enlatados ou vinho.");
            }
        } else if (!"normal".equals(tipoTaxa)) {
            throw new IllegalArgumentException("Tipo de taxa inválido: " + tipoTaxa);
        }

        return tipoTaxa;
    }

    /**
     * Retorna se o produto é biológico.
     *
     * @return `true` se o produto for biológico, `false` caso contrário.
     */
    public boolean isBiologico() {
        return biologico;
    }

    /**
     * Retorna o tipo de taxa do produto.
     *
     * @return O tipo de taxa do produto (reduzida, intermediária ou normal).
     */
    public String getTipoTaxa() {
        return tipoTaxa;
    }

    /**
     * Retorna a lista de certificações do produto.
     *
     * @return A lista de certificações.
     */
    public List<String> getCertificacoes() {
        return certificacoes;
    }

    /**
     * Retorna a categoria do produto alimentar.
     *
     * @return A categoria do produto (ex: congelados, enlatados, vinho).
     */
    public String getCategoria() {
        return categoria;
    }

    /**
     * Cria uma cópia do produto alimentar com os mesmos atributos.
     *
     * @return Uma nova instância do `ProdutoAlimentar` com os mesmos valores.
     */
    @Override
    public ProdutoAlimentar copiar() {
        return new ProdutoAlimentar(
                this.codigo,
                this.nome,
                this.descricao,
                this.quantidade,
                this.valorUnitario,
                this.biologico,
                this.tipoTaxa,
                this.certificacoes != null ? List.copyOf(this.certificacoes) : List.of(),
                this.categoria
        );
    }

    /**
     * Calcula o valor do IVA para o produto alimentar, com base na localização do cliente.
     *
     * @param localizacao Localização do cliente (Continente, Madeira ou Açores).
     * @return O valor do IVA calculado para o produto.
     */
    @Override
    public double calcularIVA(String localizacao) {
        // Agora, chama diretamente o método da classe GereIVA
        return new GereIVA().calcularIVAlimentar(this, localizacao);
    }

    /**
     * Retorna a representação textual do produto alimentar, incluindo código, nome, descrição, quantidade,
     * valor unitário, se é biológico, tipo de taxa, certificações ou categoria (dependendo da taxa).
     *
     * @return A string representando o produto alimentar.
     */
    @Override
    public String toString() {
        StringBuilder sb = new StringBuilder(super.toString());  // Adiciona código, nome e descrição da classe pai

        // Exibe se é biológico
        sb.append("Biológico=").append(biologico);

        // Exibe a taxa
        sb.append(", TipoTaxa='").append(tipoTaxa).append('\'');

        // Exibe as certificações ou categoria dependendo da taxa
        if ("reduzida".equalsIgnoreCase(tipoTaxa)) {
            sb.append(", Certificações=").append(certificacoes);
        } else if ("intermediária".equalsIgnoreCase(tipoTaxa)) {
            sb.append(", Categoria='").append(categoria).append('\'');
        }

        sb.append('}');
        return sb.toString();
    }
}
