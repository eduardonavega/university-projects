package Projeto;

import java.io.FileWriter;
import java.io.FileReader;
import java.io.IOException;
import java.time.LocalDate;
import java.util.List;
import java.util.Scanner;

import static Projeto.GereFicheiro.carregarFatura;

/**
 * Classe responsável pela gestão de faturas na aplicação.
 * Esta classe permite a criação, listagem, visualização, exportação e importação de faturas.
 * Além disso, possui métodos para calcular os totais das faturas e adicionar produtos a elas.
 */
public class GereFatura {


    private static List<Fatura> faturas;            // Lista de faturas
    private List<ProdutoAlimentar> produtosAlimentares; // Lista de produtos alimentares
    private List<ProdutoFarmacia> produtosFarmaceuticos; // Lista de produtos farmacêuticos

    /**
     * Construtor que inicializa as listas de clientes, faturas, produtos alimentares e produtos farmacêuticos.
     *
     * @param clientes              A lista de clientes cadastrados.
     * @param faturas               A lista de faturas cadastradas.
     * @param produtosAlimentares   A lista de produtos alimentares cadastrados.
     * @param produtosFarmaceuticos A lista de produtos farmacêuticos cadastrados.
     */
    public GereFatura(List<Cliente> clientes, List<Fatura> faturas, List<ProdutoAlimentar> produtosAlimentares, List<ProdutoFarmacia> produtosFarmaceuticos) {

        this.faturas = faturas;
        this.produtosAlimentares = produtosAlimentares;
        this.produtosFarmaceuticos = produtosFarmaceuticos;
    }

    /**
     * Método para listar todas as faturas registradas.
     * Para cada fatura, exibe o número da fatura, o nome do cliente, a data de emissão e o total da fatura.
     */
    public static void listarFaturas() {
        if (faturas.isEmpty()) {
            System.out.println("Não há faturas registradas.");
            return;
        }

        System.out.println("Lista de Faturas:");
        for (Fatura fatura : faturas) {
            double totalFatura = GereIVA.calcularTotalFatura(fatura);  // Calcula o total de cada fatura
            System.out.println("Número da Fatura: " + fatura.getNumero());
            System.out.println("Cliente: " + fatura.getCliente().getNome());
            System.out.println("Data: " + fatura.getData());
            System.out.printf("Total: %.2f €%n", totalFatura);
        }
    }

    /**
     * Método para adicionar um produto a uma fatura.
     *
     * @param fatura     A fatura à qual o produto será adicionado.
     * @param produto    O produto a ser adicionado à fatura.
     * @param quantidade A quantidade do produto a ser adicionada.
     */
    public static void adicionarProduto(Fatura fatura, Produto produto, int quantidade) {
        juntarProduto(fatura, produto, quantidade);

        // Grava os dados no arquivo após adicionar o produto
        GereFicheiro.gravarDados("ficheiro.txt");
    }

    static void juntarProduto(Fatura fatura, Produto produto, int quantidade) {
        Produto copiaProduto = produto.copiar();
        copiaProduto.setQuantidade(quantidade);
        fatura.getProdutos().add(copiaProduto);
    }

    /**
     * Método para buscar um produto pelo nome, nas listas de produtos alimentares ou farmacêuticos.
     *
     * @param nome O nome do produto a ser buscado.
     * @return O produto encontrado, ou null se o produto não for encontrado.
     */
    public Produto getProdutoPorNome(String nome) {
        // Verifica nos produtos alimentares
        for (ProdutoAlimentar produto : produtosAlimentares) {
            if (produto.getNome().equalsIgnoreCase(nome)) {
                return produto;
            }
        }
        // Verifica nos produtos farmacêuticos
        for (ProdutoFarmacia produto : produtosFarmaceuticos) {
            if (produto.getNome().equalsIgnoreCase(nome)) {
                return produto;
            }
        }
        return null;  // Retorna null caso não encontre o produto
    }

    /**
     * Método auxiliar para buscar um produto pelo nome, exibe uma mensagem caso não encontre.
     *
     * @param nomeProduto O nome do produto a ser buscado.
     * @return O produto encontrado, ou null se não encontrado.
     */
    private Produto buscarProdutoPorNome(String nomeProduto) {
        Produto produto = getProdutoPorNome(nomeProduto);  // Alteração aqui: método de busca por nome
        if (produto != null) {
            return produto;
        } else {
            System.out.println("Produto não encontrado.");
            return null;
        }
    }

    /**
     * Método para exportar as faturas para um arquivo de texto.
     *
     * @param caminho O caminho do arquivo onde as faturas serão exportadas.
     */
    public void exportarFaturas(String caminho) {
        try (FileWriter writer = new FileWriter(caminho)) {
            writer.write("FATURAS\n");
            for (Fatura fatura : faturas) {
                writer.write(fatura.getNumero() + ";" + fatura.getCliente().getContribuinte() + ";" + fatura.getData() + ";");
                for (Produto produto : fatura.getProdutos()) {
                    writer.write(produto.getCodigo() + "," + produto.getQuantidade() + ";");
                }
                writer.write("\n");
            }
            System.out.println("Faturas exportadas com sucesso.");
        } catch (IOException e) {
            System.out.println("Erro ao exportar as faturas: " + e.getMessage());
        }
    }

    /**
     * Método para importar faturas de um arquivo de texto.
     *
     * @param caminho O caminho do arquivo de onde as faturas serão importadas.
     */
    public void importarFaturas(String caminho) {
        try (FileReader fr = new FileReader(caminho)) {
            StringBuilder linha = new StringBuilder();
            int i;
            while ((i = fr.read()) != -1) {
                linha.append((char) i);
            }

            String[] linhas = linha.toString().split("\n");
            String secaoAtual = "";

            for (String l : linhas) {
                String linhaTrimmed = l.trim();
                if (linhaTrimmed.isEmpty()) continue;

                if (linhaTrimmed.equalsIgnoreCase("FATURAS")) {
                    secaoAtual = "FATURAS";
                    continue;
                }

                if (secaoAtual.equals("FATURAS")) {
                    carregarFatura(linhaTrimmed);
                }
            }
            System.out.println("Faturas importadas com sucesso.");
        } catch (IOException e) {
            System.out.println("Erro ao importar as faturas: " + e.getMessage());
        }
    }

    /**
     * Método para obter uma fatura pelo número.
     *
     * @param numeroFatura O número da fatura.
     * @return A fatura com o número correspondente ou null se não encontrada.
     */
    public static Fatura getFaturaPorNumero(int numeroFatura) {
        for (Fatura fatura : faturas) {
            if (fatura.getNumero() == numeroFatura) {
                return fatura;
            }
        }
        return null;
    }

    /**
     * Método para visualizar os detalhes de uma fatura, como o cliente, a data, os produtos e o total.
     *
     * @param numeroFatura O número da fatura a ser visualizada.
     */
    public static void visualizarFatura(int numeroFatura) {
        Fatura fatura = getFaturaPorNumero(numeroFatura);

        if (fatura != null) {
            // Exibe as informações da fatura
            System.out.println("Fatura número: " + fatura.getNumero());
            System.out.println("Cliente: " + fatura.getCliente().getNome());
            System.out.println("Data: " + fatura.getData());
            System.out.println("Produtos:");
            for (Produto produto : fatura.getProdutos()) {
                System.out.println("Produto: " + produto.getNome() + ", Quantidade: " + produto.getQuantidade() + ", Preço Unitário: " + produto.getValorUnitario());
            }
            GereIVA.imprimirTotais(fatura); // Chama o cálculo total da fatura
        } else {
            System.out.println("Fatura não encontrada.");
        }
    }

    /**
     * Método para criar ou editar faturas.
     * Caso a fatura já exista, ela pode ser editada. Caso contrário, uma nova fatura será criada.
     * Após a criação ou edição, os dados são gravados no arquivo.
     */

    protected void criarEditarFatura(Scanner ler) {
        int numeroFatura = Validacoes.validarFatura(ler);

        Fatura faturaExistente = getFaturaPorNumero(numeroFatura);  // Verifica se a fatura já existe

        if (faturaExistente != null) {
            // Se a fatura existir, pergunta se deseja editar
            System.out.println("Fatura encontrada. Deseja editar os produtos? (S/N)");
            String resposta = Validacoes.validarSimNao(ler);

            if (resposta.equalsIgnoreCase("S")) {
                // Permite ao usuário editar os produtos da fatura
                System.out.println("Fatura será editada.");
                editarProdutosDaFatura(faturaExistente, ler);
                System.out.println("Produtos da fatura atualizados com sucesso!");

                // Grava os dados no arquivo
                GereFicheiro.gravarDados("ficheiro.txt");
            } else {
                System.out.println("Edição cancelada.");
            }
        } else {
            // Caso a fatura não exista, cria uma nova fatura
            System.out.println("Fatura não encontrada. Criando uma nova fatura...");
            String contribuinte = Validacoes.validarContribuinte(ler);

            Cliente cliente = Cliente.getClientePorContribuinte(contribuinte);  // Verifica se o cliente existe

            if (cliente != null) {
                // Criação da fatura com dados do cliente e número
                Fatura novaFatura = new Fatura(numeroFatura, cliente, LocalDate.now());

                // Adiciona a nova fatura à lista de faturas
                faturas.add(novaFatura);
                System.out.println("Fatura criada com sucesso!");

                // Permite ao usuário adicionar produtos à nova fatura
                adicionarProdutosAFatura(novaFatura, ler);

                // Grava os dados no arquivo
                GereFicheiro.gravarDados("ficheiro.txt");
            } else {
                System.out.println("Cliente não encontrado.");
            }
        }
    }

    /**
     * Método para editar os produtos de uma fatura existente.
     * Permite adicionar ou remover produtos na fatura.
     *
     * @param faturaExistente A fatura que será editada.
     * @param ler             O Scanner para ler as entradas do usuário.
     */
    private void editarProdutosDaFatura(Fatura faturaExistente, Scanner ler) {
        boolean continuarEditando = true;

        while (continuarEditando) {
            String nomeProduto = Validacoes.validarNomeProduto(ler);

            if (nomeProduto.equals("0")) {
                continuarEditando = false;
            } else {
                Produto produto = buscarProdutoPorNome(nomeProduto);  // Busca o produto pelo nome

                if (produto != null) {
                    int quantidade = Validacoes.validarQuantidade(ler);

                    // Adiciona ou atualiza o produto na fatura
                    boolean produtoEncontrado = false;
                    for (Produto p : faturaExistente.getProdutos()) {
                        if (p.getCodigo().equals(produto.getCodigo())) {
                            p.setQuantidade(quantidade);  // Atualiza a quantidade do produto
                            produtoEncontrado = true;
                            break;
                        }
                    }

                    if (!produtoEncontrado) {
                        // Se o produto não foi encontrado na fatura, adiciona um novo produto
                        GereFatura.adicionarProduto(faturaExistente, produto, quantidade);
                    }

                    System.out.println("Produto adicionado/atualizado com sucesso!");
                } else {
                    System.out.println("Produto não encontrado.");
                }
            }
        }
    }


    /**
     * Método para adicionar produtos à fatura.
     *
     * @param fatura A fatura à qual os produtos serão adicionados.
     * @param ler    O Scanner para ler as entradas do usuário.
     */
    private void adicionarProdutosAFatura(Fatura fatura, Scanner ler) {
        boolean adicionarOutroProduto = true;

        while (adicionarOutroProduto) {
            String nomeProduto = Validacoes.validarNomeProduto(ler);

            if (nomeProduto.equals("0")) {
                adicionarOutroProduto = false;
            } else {
                Produto produto = buscarProdutoPorNome(nomeProduto);  // Busca o produto pelo nome

                if (produto != null) {
                    int quantidade = Validacoes.validarQuantidade(ler);

                    // Adiciona o produto à fatura
                    adicionarProduto(fatura, produto, quantidade);

                }
            }
        }
    }

}