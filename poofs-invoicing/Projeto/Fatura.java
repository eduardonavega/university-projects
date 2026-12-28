package Projeto;

import java.io.Serializable;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;

/**
 * Representa uma fatura emitida para um cliente.
 * A classe contém informações sobre o número da fatura, o cliente associado,
 * a data de emissão da fatura, e a lista de produtos que fazem parte da fatura.
 */
public class Fatura implements Serializable {

    private int numero;             // Número da fatura
    private Cliente cliente;        // Cliente associado à fatura
    private LocalDate data;         // Data de emissão da fatura
    private List<Produto> produtos; // Lista de produtos incluídos na fatura

    /**
     * Construtor da classe Fatura.
     * Inicializa os atributos de número da fatura, cliente e data.
     * A lista de produtos é inicializada como uma lista vazia.
     *
     * @param numero O número da fatura.
     * @param cliente O cliente que está associado à fatura.
     * @param data A data de emissão da fatura.
     * @throws IllegalArgumentException Se o cliente ou a data forem nulos.
     */
    public Fatura(int numero, Cliente cliente, LocalDate data) {
        if (cliente == null || data == null) {
            throw new IllegalArgumentException("Cliente e Data não podem ser nulos.");
        }
        this.numero = numero;
        this.cliente = cliente;
        this.data = data;
        this.produtos = new ArrayList<>();
    }

    /**
     * Retorna a lista de produtos associados a esta fatura.
     *
     * @return A lista de produtos.
     */
    public List<Produto> getProdutos() {
        return produtos;
    }

    /**
     * Retorna o cliente associado a esta fatura.
     *
     * @return O cliente da fatura.
     */
    public Cliente getCliente() {
        return cliente;
    }

    /**
     * Retorna o número da fatura.
     *
     * @return O número da fatura.
     */
    public int getNumero() {
        return numero;
    }

    /**
     * Retorna a data de emissão da fatura.
     *
     * @return A data da fatura.
     */
    public LocalDate getData() {
        return data;
    }

    /**
     * Retorna uma representação em string da fatura.
     * A string contém o número da fatura, o nome do cliente, a data da fatura e a lista de produtos.
     *
     * @return A string representando a fatura.
     */
    @Override
    public String toString() {
        StringBuilder sb = new StringBuilder();
        sb.append("Fatura{")
                .append("numero=").append(numero)
                .append(", cliente=").append(cliente.getNome())
                .append(", data=").append(data)
                .append(", produtos=").append(produtos)
                .append('}');
        return sb.toString();
    }
}
