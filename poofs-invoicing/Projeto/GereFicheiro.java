package Projeto;

import java.io.*;
import java.util.*;
import java.time.LocalDate;

/**
 * Classe responsável pela gestão de dados persistentes, como clientes, faturas e produtos.
 * Esta classe permite carregar e gravar dados de clientes, faturas e produtos alimentares e farmacêuticos
 * a partir de um arquivo de texto.
 */
public class GereFicheiro {

    private static List<Cliente> clientes;                  // Lista de clientes registrados
    private static List<Fatura> faturas;                    // Lista de faturas registradas
    private static List<ProdutoAlimentar> produtosAlimentares; // Lista de produtos alimentares registrados
    private static List<ProdutoFarmacia> produtosFarmaceuticos; // Lista de produtos farmacêuticos registrados

    /**
     * Construtor que inicializa as listas de clientes, faturas, produtos alimentares e produtos farmacêuticos.
     */
    public GereFicheiro() {
        this.clientes = new ArrayList<>();
        this.faturas = new ArrayList<>();
        this.produtosAlimentares = new ArrayList<>();
        this.produtosFarmaceuticos = new ArrayList<>();
    }

    /**
     * Método responsável por gravar todos os dados no arquivo.
     * Este método grava as informações de clientes, faturas e produtos no arquivo especificado.
     *
     * @param caminhoFicheiro O caminho do arquivo onde os dados serão gravados.
     */
    public static void gravarDados(String caminhoFicheiro) {
        try (BufferedWriter writer = new BufferedWriter(new FileWriter(caminhoFicheiro))) {
            gravarClientes(writer);  // Grava os dados dos clientes
            gravarFaturas(writer);   // Grava as faturas
            gravarProdutos(writer, "PRODUTOS_ALIMENTARES", produtosAlimentares);  // Grava os produtos alimentares
            gravarProdutos(writer, "PRODUTOS_FARMACEUTICOS", produtosFarmaceuticos);  // Grava os produtos farmacêuticos
            System.out.println("Dados gravados com sucesso.");
        } catch (IOException e) {
            System.out.println("Erro ao gravar os dados: " + e.getMessage());
        }
    }

    /**
     * Método privado para gravar os dados dos clientes no arquivo.
     *
     * @param writer O BufferedWriter para escrever no arquivo.
     * @throws IOException Se ocorrer um erro ao gravar os dados.
     */
    private static void gravarClientes(BufferedWriter writer) throws IOException {
        writer.write("CLIENTES\n");
        for (Cliente cliente : clientes) {
            writer.write(cliente.getNome() + ";" + cliente.getContribuinte() + ";" + cliente.getLocalizacao() + "\n");
        }
    }

    /**
     * Método privado para gravar as faturas no arquivo.
     *
     * @param writer O BufferedWriter para escrever no arquivo.
     * @throws IOException Se ocorrer um erro ao gravar os dados.
     */
    private static void gravarFaturas(BufferedWriter writer) throws IOException {
        writer.write("FATURAS\n");
        for (Fatura fatura : faturas) {
            writer.write(fatura.getNumero() + ";" + fatura.getCliente().getContribuinte() + ";" + fatura.getData() + ";");

            // Grava os produtos, se houver
            if (!fatura.getProdutos().isEmpty()) {
                for (Produto produto : fatura.getProdutos()) {
                    // Grava o código do produto e a quantidade
                    writer.write(produto.getCodigo() + "," + produto.getQuantidade() + ";");
                }
            }
            writer.write("\n");
        }
    }

    /**
     * Método privado para gravar os dados dos produtos alimentares e farmacêuticos no arquivo.
     *
     * @param writer O BufferedWriter para escrever no arquivo.
     * @param tipoProduto O tipo de produto ("PRODUTOS_ALIMENTARES" ou "PRODUTOS_FARMACEUTICOS").
     * @param produtos A lista de produtos alimentares ou farmacêuticos.
     * @throws IOException Se ocorrer um erro ao gravar os dados.
     */
    private static void gravarProdutos(BufferedWriter writer, String tipoProduto, List<? extends Produto> produtos) throws IOException {
        writer.write(tipoProduto + "\n");
        for (Produto produto : produtos) {
            if (produto instanceof ProdutoAlimentar) {
                ProdutoAlimentar p = (ProdutoAlimentar) produto;
                writer.write(p.getCodigo() + ";" +
                        p.getNome() + ";" +
                        p.getDescricao() + ";" +
                        p.getQuantidade() + ";" +
                        p.getValorUnitario() + ";" +
                        p.isBiologico() + ";" +
                        p.getTipoTaxa() + ";" +
                        (p.getCategoria() != null ? p.getCategoria() : String.join(",", p.getCertificacoes())) + "\n");
            } else if (produto instanceof ProdutoFarmacia) {
                ProdutoFarmacia p = (ProdutoFarmacia) produto;
                writer.write(p.getCodigo() + ";" +
                        p.getNome() + ";" +
                        p.getDescricao() + ";" +
                        p.getQuantidade() + ";" +
                        p.getValorUnitario() + ";" +
                        p.isPrescricao() + ";" +
                        p.getDetalhe() + "\n");
            }
        }
    }

    /**
     * Método responsável por carregar todos os dados de um arquivo.
     * Este método carrega as informações de clientes, faturas e produtos do arquivo especificado.
     *
     * @param caminhoFicheiro O caminho do arquivo de onde os dados serão carregados.
     */
    public void carregarDados(String caminhoFicheiro) {
        try (BufferedReader br = new BufferedReader(new FileReader(caminhoFicheiro))) {
            String linha;
            String secaoAtual = "";
            List<String> linhasFaturas = new ArrayList<>();

            while ((linha = br.readLine()) != null) {
                linha = linha.trim();
                if (linha.isEmpty()) continue;

                if (linha.equalsIgnoreCase("CLIENTES") ||
                        linha.equalsIgnoreCase("FATURAS") ||
                        linha.equalsIgnoreCase("PRODUTOS_ALIMENTARES") ||
                        linha.equalsIgnoreCase("PRODUTOS_FARMACEUTICOS")) {
                    secaoAtual = linha.toUpperCase();
                    continue;
                }

                switch (secaoAtual) {
                    case "CLIENTES":
                        carregarCliente(linha);
                        break;
                    case "FATURAS":
                        linhasFaturas.add(linha);
                        break;
                    case "PRODUTOS_ALIMENTARES":
                        carregarProdutoAlimentar(linha);
                        break;
                    case "PRODUTOS_FARMACEUTICOS":
                        carregarProdutoFarmaceutico(linha);
                        break;
                    default:
                        System.out.println("Seção desconhecida: " + secaoAtual);
                }
            }
            linhasFaturas.forEach(GereFicheiro::carregarFatura);
            System.out.println("Dados carregados com sucesso.");
        } catch (IOException e) {
            System.out.println("Erro ao carregar os dados: " + e.getMessage());
        }
    }

    static void registarCliente(Cliente cliente) {
        clientes.add(cliente);
    }

    /**
     * Método privado para carregar os dados de um cliente a partir de uma linha.
     *
     * @param linha A linha do arquivo contendo os dados do cliente.
     */
    private void carregarCliente(String linha) {
        try {
            String[] dados = linha.split(";");
            String nome = dados[0];
            String contribuinte = dados[1];
            String localizacao = dados[2];
            clientes.add(new Cliente(nome, contribuinte, localizacao));
        } catch (Exception e) {
            System.out.println("Erro ao carregar cliente: " + linha);
        }
    }

    /**
     * Método privado para carregar os dados de uma fatura a partir de uma linha.
     *
     * @param linha A linha do arquivo contendo os dados da fatura.
     */
    // Método para carregar faturas do arquivo
    public static void carregarFatura(String linha) {
        try {
            String[] dados = linha.split(";");
            int numero = Integer.parseInt(dados[0]);
            String contribuinteCliente = dados[1];
            LocalDate data = LocalDate.parse(dados[2]);
            Cliente cliente = Cliente.getClientePorContribuinte(contribuinteCliente);

            if (cliente == null) {
                System.out.println("Cliente não encontrado para a fatura: " + linha);
                return;
            }

            if (GereFatura.getFaturaPorNumero(numero) != null) {
                System.out.println("Fatura já existente ignorada: " + numero);
                return;
            }

            Fatura fatura = new Fatura(numero, cliente, data);

            // A partir do índice 3, os dados são os produtos da fatura
            for (int i = 3; i < dados.length; i++) {
                String[] produtoInfo = dados[i].split(",");
                String codigoProduto = produtoInfo[0]; // Produto pode ser Alimentar ou Farmacêutico
                int quantidade = Integer.parseInt(produtoInfo[1]);

                Produto produto = getProdutoPorCodigo(codigoProduto);
                if (produto == null) {
                    System.out.println("Produto não encontrado: " + codigoProduto + " na fatura " + numero);
                    continue;
                }

                // Chama o método adicionarProduto com os três parâmetros: fatura, produto e quantidade
                GereFatura.juntarProduto(fatura, produto, quantidade);
            }
            faturas.add(fatura);
        } catch (Exception e) {
            System.out.println("Erro ao carregar fatura: " + linha);
        }
    }


    /**
     * Método privado para carregar os dados de um produto alimentar a partir de uma linha.
     *
     * @param linha A linha do arquivo contendo os dados do produto alimentar.
     */
    private void carregarProdutoAlimentar(String linha) {
        try {
            String[] dados = linha.split(";");
            String codigo = dados[0];
            String nome = dados[1];
            String descricao = dados[2];
            int quantidade = Integer.parseInt(dados[3]);
            double valorUnitario = Double.parseDouble(dados[4]);
            boolean biologico = Boolean.parseBoolean(dados[5]);
            String taxa = dados[6];
            String detalhe = dados.length > 7 ? dados[7] : "";
            boolean intermediaria = taxa.equalsIgnoreCase("intermediária");
            List<String> certificacoes = intermediaria || detalhe.isEmpty() ? List.of() : Arrays.asList(detalhe.split(","));

            ProdutoAlimentar produto = new ProdutoAlimentar(
                    codigo,
                    nome,
                    descricao,
                    quantidade,
                    valorUnitario,
                    biologico,
                    taxa,
                    certificacoes,
                    intermediaria ? detalhe : null // Sem categoria para este exemplo
            );
            produtosAlimentares.add(produto);
        } catch (Exception e) {
            System.out.println("Erro ao carregar produto alimentar: " + linha);
        }
    }

    /**
     * Método privado para carregar os dados de um produto farmacêutico a partir de uma linha.
     *
     * @param linha A linha do arquivo contendo os dados do produto farmacêutico.
     */
    private void carregarProdutoFarmaceutico(String linha) {
        try {
            String[] dados = linha.split(";");
            String codigo = dados[0];
            String nome = dados[1];
            String descricao = dados[2];
            int quantidade = Integer.parseInt(dados[3]);
            double valorUnitario = Double.parseDouble(dados[4]);
            boolean prescricao = Boolean.parseBoolean(dados[5]);
            String detalhe = dados[6];

            ProdutoFarmacia produto = new ProdutoFarmacia(
                    codigo,
                    nome,
                    descricao,
                    quantidade,
                    valorUnitario,
                    prescricao,
                    detalhe
            );
            produtosFarmaceuticos.add(produto);
        } catch (Exception e) {
            System.out.println("Erro ao carregar produto farmacêutico: " + linha);
        }
    }

    /**
     * Método privado para buscar um produto a partir do código.
     *
     * @param codigo O código do produto a ser procurado.
     * @return O produto correspondente ao código ou null caso não seja encontrado.
     */
    public static Produto getProdutoPorCodigo(String codigo) {
        // Verifica nos produtos alimentares
        for (ProdutoAlimentar produto : produtosAlimentares) {
            if (produto.getCodigo().equalsIgnoreCase(codigo)) {
                return produto;
            }
        }

        // Verifica nos produtos farmacêuticos
        for (ProdutoFarmacia produto : produtosFarmaceuticos) {
            if (produto.getCodigo().equalsIgnoreCase(codigo)) {
                return produto;
            }
        }

        // Retorna null caso não encontre
        return null;
    }


    /**
     * Método para obter a lista de clientes.
     *
     * @return A lista de clientes.
     */
    public List<Cliente> getClientes() {
        return clientes;
    }

    /**
     * Método para obter a lista de faturas.
     *
     * @return A lista de faturas.
     */
    public static List<Fatura> getFaturas() {
        return faturas;
    }

    /**
     * Método para obter a lista de produtos alimentares.
     *
     * @return A lista de produtos alimentares.
     */
    public List<ProdutoAlimentar> getProdutosAlimentares() {
        return produtosAlimentares;
    }



    /**
     * Método para obter a lista de produtos farmacêuticos.
     *
     * @return A lista de produtos farmacêuticos.
     */
    public List<ProdutoFarmacia> getProdutosFarmaceuticos() {
        return produtosFarmaceuticos;
    }
}
