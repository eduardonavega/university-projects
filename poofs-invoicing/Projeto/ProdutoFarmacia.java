package Projeto;

import java.util.Arrays;
import java.util.List;

/**
 * Classe que representa um produto farmacêutico, incluindo suas informações sobre prescrição, detalhe e categoria.
 * Esta classe herda de `Produto` e é especializada para lidar com produtos farmacêuticos, que podem ser com ou sem prescrição.
 * Dependendo do tipo de prescrição, o detalhe pode ser o nome do médico ou a categoria do produto (para produtos sem prescrição).
 */
public class ProdutoFarmacia extends Produto {

    /** Indica se o produto é sujeito a prescrição médica */
    private boolean prescricao;

    /** Detalhe sobre o produto (nome do médico para produtos com prescrição ou categoria para produtos sem prescrição) */
    private String detalhe;

    /** Lista de categorias permitidas para produtos sem prescrição */
    private static final List<String> CATEGORIAS_PERMITIDAS = Arrays.asList("beleza", "bem-estar", "bebés", "animais", "outro");

    /**
     * Construtor da classe `ProdutoFarmacia` que inicializa todos os atributos essenciais do produto farmacêutico.
     *
     * @param codigo Código único do produto.
     * @param nome Nome do produto.
     * @param descricao Descrição do produto.
     * @param quantidade Quantidade disponível do produto.
     * @param valorUnitario Valor unitário do produto (sem IVA).
     * @param prescricao Indica se o produto exige prescrição médica.
     * @param detalhe O médico (para prescrição) ou a categoria (para produtos sem prescrição).
     */
    public ProdutoFarmacia(String codigo, String nome, String descricao, int quantidade, double valorUnitario,
                           boolean prescricao, String detalhe) {
        super(codigo, nome, descricao, quantidade, valorUnitario);
        this.prescricao = prescricao;
        this.detalhe = validarDetalhe(prescricao, detalhe);
    }

    /**
     * Valida o detalhe do produto com base no tipo de prescrição.
     * Para produtos com prescrição, o detalhe deve ser o nome do médico.
     * Para produtos sem prescrição, o detalhe deve ser uma categoria válida.
     *
     * @param prescricao Indica se o produto exige prescrição médica.
     * @param detalhe O médico ou categoria do produto.
     * @return O detalhe validado.
     * @throws IllegalArgumentException Se o detalhe for inválido para o tipo de prescrição.
     */
    private String validarDetalhe(boolean prescricao, String detalhe) {
        if (prescricao) {
            if (detalhe == null || detalhe.trim().isEmpty()) {
                throw new IllegalArgumentException("Produtos com prescrição devem indicar o médico responsável.");
            }
        } else {
            if (detalhe == null || !CATEGORIAS_PERMITIDAS.contains(detalhe.toLowerCase())) {
                throw new IllegalArgumentException("Produtos sem prescrição devem pertencer a uma das categorias permitidas: " +
                        CATEGORIAS_PERMITIDAS);
            }
        }
        return detalhe;
    }

    /**
     * Retorna se o produto exige prescrição médica.
     *
     * @return `true` se o produto exigir prescrição, `false` caso contrário.
     */
    public boolean isPrescricao() {
        return prescricao;
    }

    /**
     * Retorna o detalhe do produto.
     * Para produtos com prescrição, retorna o nome do médico.
     * Para produtos sem prescrição, retorna a categoria do produto.
     *
     * @return O detalhe do produto.
     */
    public String getDetalhe() {
        return detalhe;
    }

    /**
     * Cria uma cópia do produto farmacêutico com os mesmos atributos.
     *
     * @return Uma nova instância do `ProdutoFarmacia` com os mesmos valores.
     */
    @Override
    public ProdutoFarmacia copiar() {
        return new ProdutoFarmacia(
                this.codigo,
                this.nome,
                this.descricao,
                this.quantidade,
                this.valorUnitario,
                this.prescricao,
                this.detalhe
        );
    }

    /**
     * Calcula o valor do IVA para o produto farmacêutico, com base na localização do cliente.
     *
     * @param localizacao Localização do cliente (Continente, Madeira ou Açores).
     * @return O valor do IVA calculado para o produto.
     */
    @Override
    public double calcularIVA(String localizacao) {
        // Chama diretamente o método da classe GereIVA
        return new GereIVA().calcularIVAFarmacia(this, localizacao);
    }

    /**
     * Retorna a representação textual do produto farmacêutico, incluindo código, nome, descrição, quantidade,
     * valor unitário, se é de prescrição e o detalhe (médico ou categoria).
     *
     * @return A string representando o produto farmacêutico.
     */
    @Override
    public String toString() {
        StringBuilder sb = new StringBuilder();
        sb.append(super.toString());  // Adiciona código, nome e descrição da classe pai

        sb.append("prescricao=")
                .append(prescricao ? "Sim" : "Não");

        if (prescricao) {
            sb.append(", Médico: ").append(detalhe);
        } else {
            sb.append(", Categoria: ").append(detalhe);
        }

        sb.append('}');
        return sb.toString();
    }
}
