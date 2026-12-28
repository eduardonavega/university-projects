package Projeto;

/**
 * Classe abstrata que representa um produto genérico, com propriedades e métodos comuns a todos os tipos de produtos.
 * A classe define os atributos básicos do produto, como código, nome, descrição, quantidade e valor unitário,
 * além de métodos para calcular o IVA e o total (com ou sem IVA) de um produto.
 * As subclasses de `Produto` devem implementar os métodos abstratos relacionados ao cálculo do IVA e à cópia do produto.
 */
public abstract class Produto {

    /** Código único do produto */
    protected String codigo;

    /** Nome do produto */
    protected String nome;

    /** Descrição do produto */
    protected String descricao;

    /** Quantidade disponível do produto */
    protected int quantidade;

    /** Valor unitário do produto (sem IVA) */
    protected double valorUnitario;

    /**
     * Construtor da classe `Produto` que inicializa todos os atributos essenciais do produto.
     *
     * @param codigo Código único do produto.
     * @param nome Nome do produto.
     * @param descricao Descrição detalhada do produto.
     * @param quantidade Quantidade disponível do produto.
     * @param valorUnitario Valor unitário do produto, sem considerar o IVA.
     */
    public Produto(String codigo, String nome, String descricao, int quantidade, double valorUnitario) {
        this.codigo = codigo;
        this.nome = nome;
        this.descricao = descricao;
        this.quantidade = quantidade;
        this.valorUnitario = valorUnitario;
    }

    /**
     * Retorna o código único do produto.
     *
     * @return O código do produto.
     */
    public String getCodigo() {
        return codigo;
    }

    /**
     * Retorna o nome do produto.
     *
     * @return O nome do produto.
     */
    public String getNome() {
        return nome;
    }

    /**
     * Retorna a descrição do produto.
     *
     * @return A descrição do produto.
     */
    public String getDescricao() {
        return descricao;
    }

    /**
     * Retorna a quantidade disponível do produto.
     *
     * @return A quantidade do produto.
     */
    public int getQuantidade() {
        return quantidade;
    }

    /**
     * Define a quantidade disponível do produto.
     *
     * @param quantidade A nova quantidade do produto.
     */
    public void setQuantidade(int quantidade) {
        this.quantidade = quantidade;
    }

    /**
     * Retorna o valor unitário do produto, sem IVA.
     *
     * @return O valor unitário do produto.
     */
    public double getValorUnitario() {
        return valorUnitario;
    }

    /**
     * Método abstrato que deve ser implementado pelas subclasses para calcular o IVA do produto,
     * com base na localização do cliente.
     *
     * @param localizacao A localização do cliente (Continente, Madeira ou Açores).
     * @return O valor do IVA calculado para o produto.
     */
    public abstract double calcularIVA(String localizacao);

    /**
     * Calcula o valor total do produto sem considerar o IVA.
     *
     * @return O total sem IVA, que é o valor unitário multiplicado pela quantidade.
     */
    public double calcularTotalSemIVA() {
        return quantidade * valorUnitario;
    }

    /**
     * Calcula o valor total do produto, incluindo o IVA, com base na localização do cliente.
     *
     * @param localizacao A localização do cliente (Continente, Madeira ou Açores).
     * @return O total com IVA, que é a soma do total sem IVA e o IVA calculado.
     */
    public double calcularTotalComIVA(String localizacao) {
        return calcularTotalSemIVA() * (1 + calcularIVA(localizacao) / 100);
    }

    /**
     * Método abstrato que deve ser implementado pelas subclasses para criar uma cópia do produto.
     *
     * @return Uma nova instância do produto com os mesmos valores.
     */
    public abstract Produto copiar(); // Método abstrato para ser implementado nas subclasses

    /**
     * Representação textual do produto, incluindo seu código, nome, descrição, quantidade e valor unitário.
     *
     * @return A string representando o produto.
     */
    @Override
    public String toString() {
        return "Produto{" +
                "codigo='" + codigo + '\'' +
                ", nome='" + nome + '\'' +
                ", descricao='" + descricao + '\'' +
                ", quantidade=" + quantidade +
                ", valorUnitario=" + valorUnitario +
                '}';
    }
}
