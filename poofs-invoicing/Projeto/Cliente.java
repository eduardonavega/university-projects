package Projeto;

import java.io.Serializable;
import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;

/**
 * Representa um cliente no sistema.
 * A classe armazena informações sobre o nome, número de contribuinte e a localização do cliente,
 * além de gerenciar uma lista estática de clientes registrados.
 */
public class Cliente implements Serializable {
    private String nome;            // Nome do cliente
    private String contribuinte;    // Número de contribuinte do cliente
    private String localizacao;     // Localização do cliente (Continente, Madeira, Açores)

    private static List<Cliente> clientes = new ArrayList<>();  // Lista estática de clientes registrados

    /**
     * Construtor da classe Cliente. Cria um cliente com o nome, número de contribuinte e localização fornecidos.
     *
     * @param nome O nome do cliente.
     * @param contribuinte O número de contribuinte do cliente.
     * @param localizacao A localização do cliente (Continente, Madeira, Açores).
     * @throws IllegalArgumentException Se qualquer dos parâmetros for nulo ou vazio.
     */
    public Cliente(String nome, String contribuinte, String localizacao) throws IllegalArgumentException {
        if (nome == null || nome.trim().isEmpty()) {
            throw new IllegalArgumentException("Nome não pode ser vazio.");
        }
        if (contribuinte == null || contribuinte.trim().isEmpty()) {
            throw new IllegalArgumentException("Número de Contribuinte não pode ser vazio.");
        }
        if (localizacao == null || localizacao.trim().isEmpty()) {
            throw new IllegalArgumentException("Localização não pode ser vazia.");
        }
        this.nome = nome;
        this.contribuinte = contribuinte;
        this.localizacao = localizacao;

        // Adiciona o cliente à lista de clientes registrados
        clientes.add(this);
    }

    /**
     * Retorna o nome do cliente.
     *
     * @return O nome do cliente.
     */
    public String getNome() {
        return nome;
    }

    /**
     * Retorna o número de contribuinte do cliente.
     *
     * @return O número de contribuinte do cliente.
     */
    public String getContribuinte() {
        return contribuinte;
    }

    /**
     * Retorna a localização do cliente.
     *
     * @return A localização do cliente.
     */
    public String getLocalizacao() {
        return localizacao;
    }

    /**
     * Exibe a lista de clientes registrados.
     * Caso não haja clientes registrados, exibe uma mensagem informando.
     */
    public static void listarClientes() {
        if (clientes.isEmpty()) {
            System.out.println("Não há clientes registrados.");
            return;
        }

        System.out.println("Lista de Clientes:");
        for (Cliente cliente : clientes) {
            System.out.println("Nome: " + cliente.getNome() + ", Contribuinte: " + cliente.getContribuinte() + ", Localização: " + cliente.getLocalizacao());
        }
    }

    /**
     * Retorna um cliente específico com base no número de contribuinte.
     *
     * @param contribuinte O número de contribuinte do cliente.
     * @return O cliente correspondente ao número de contribuinte, ou null se não encontrado.
     */
    public static Cliente getClientePorContribuinte(String contribuinte) {
        for (Cliente cliente : clientes) {
            if (cliente.getContribuinte().equals(contribuinte)) {
                return cliente;
            }
        }
        return null;
    }

    /**
     * Solicita ao usuário os dados necessários para criar ou editar um cliente e registra o novo cliente.
     *
     * @param ler O objeto Scanner utilizado para leitura de dados do usuário.
     */
    protected static void criarEditarCliente(Scanner ler) {

        String contribuinte = Validacoes.validarContribuinte(ler);
        if (contribuinte.equals("0")) {
            System.out.println("Operação cancelada.");
            return;
        }
        Cliente clienteExistente = getClientePorContribuinte(contribuinte);

        if (clienteExistente != null) {
            // Se o cliente existir, pergunta se deseja editar
            System.out.println("Cliente encontrado. Deseja editar os dados? (S/N)");
            String resposta = Validacoes.validarSimNao(ler);

            if (resposta.equalsIgnoreCase("S")) {
                // Edita o nome
                System.out.println("Digite o novo nome do cliente (ou 0 para manter o atual):");
                String novoNome = Validacoes.validarNomeCliente(ler);
                if (!novoNome.equals("0")) {
                    clienteExistente.setNome(novoNome);
                }

                // Edita o número de contribuinte
                System.out.println("Digite o novo número de contribuinte (ou 0 para manter o atual):");
                String novoContribuinte = Validacoes.validarContribuinte(ler);
                Cliente outroCliente = getClientePorContribuinte(novoContribuinte);
                if (outroCliente != null && outroCliente != clienteExistente) {
                    System.out.println("Já existe um cliente com esse contribuinte. Mantendo o atual.");
                } else if (!novoContribuinte.equals("0")) {
                    // Atualiza o número de contribuinte
                    clienteExistente.contribuinte = novoContribuinte;
                }

                // Edita a localização com opções
                System.out.println("Digite a nova localização:");
                clienteExistente.setLocalizacao(Validacoes.validarLocalizacao(ler));

                System.out.println("Dados do cliente atualizados com sucesso!");

                // Grava os dados no arquivo
                GereFicheiro.gravarDados("ficheiro.txt");
            } else {
                System.out.println("Edição cancelada.");
            }
        } else {
            // Caso o cliente não exista, cria um novo cliente
            System.out.println("Cliente não encontrado. Criando um novo cliente...");
            System.out.println("Digite o nome do cliente:");
            String nome = Validacoes.validarNomeCliente(ler);

            // Escolha de localização
            String localizacao = Validacoes.validarLocalizacao(ler);

            try {
                GereFicheiro.registarCliente(new Cliente(nome, contribuinte, localizacao));
                System.out.println("Cliente criado com sucesso!");



                // Grava os dados no arquivo
                GereFicheiro.gravarDados("ficheiro.txt");
            } catch (IllegalArgumentException e) {
                System.out.println("Erro ao criar cliente: " + e.getMessage());
            }
        }
    }

    /**
     * Define o nome do cliente.
     *
     * @param nome O nome do cliente a ser definido.
     * @throws IllegalArgumentException Se o nome for nulo ou vazio.
     */
    public void setNome(String nome) {
        if (nome == null || nome.trim().isEmpty()) {
            throw new IllegalArgumentException("Nome não pode ser vazio.");
        }
        this.nome = nome;
    }

    /**
     * Define a localização do cliente.
     *
     * @param localizacao A localização do cliente a ser definida.
     * @throws IllegalArgumentException Se a localização for nula ou vazia.
     */
    public void setLocalizacao(String localizacao) {
        if (localizacao == null || localizacao.trim().isEmpty()) {
            throw new IllegalArgumentException("Localização não pode ser vazia.");
        }
        this.localizacao = localizacao;
    }


    /**
     * Retorna uma representação em string do cliente.
     * Exibe os detalhes do cliente, como nome, número de contribuinte e localização.
     *
     * @return A string com as informações do cliente.
     */
    @Override
    public String toString() {
        return "Nome: " + nome + "\nNúmero de Contribuinte: " + contribuinte + "\nLocalização: " + localizacao;
    }
}
