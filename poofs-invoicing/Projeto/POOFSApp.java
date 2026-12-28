package Projeto;

import java.util.Scanner;

/**
 * A classe principal da aplicação POO Financial Services (POOFS).
 * Esta classe oferece um menu interativo para o usuário criar, editar e listar clientes e faturas,
 * bem como importar e exportar faturas de/para arquivos de texto.
 */
public class POOFSApp {
    private GereFicheiro gereFicheiro; // Gerenciador de ficheiros (clientes e faturas)
    private GereFatura gereFatura; // Gerenciador de faturas

    /**
     * Construtor da classe POOFSApp. Inicializa o gerenciador de ficheiros e o gerenciador de faturas.
     */
    public POOFSApp() {
        gereFicheiro = new GereFicheiro();  // Inicializa o gerenciador de ficheiros
        gereFatura = new GereFatura(
                gereFicheiro.getClientes(),
                gereFicheiro.getFaturas(),
                gereFicheiro.getProdutosAlimentares(),
                gereFicheiro.getProdutosFarmaceuticos()
        );
    }

    /**
     * Método principal que executa a aplicação. Exibe o menu de opções e permite a interação do usuário.
     *
     * @param args Argumentos de linha de comando (não utilizados nesta aplicação)
     */
    public static void main(String[] args) {
        Scanner ler = new Scanner(System.in);
        POOFSApp app = new POOFSApp(); // Cria uma instância da aplicação
        int valor; // Variável para armazenar a opção escolhida pelo usuário

        // Carregar dados do arquivo
        app.gereFicheiro.carregarDados("ficheiro.txt");

        // Exibe o menu até que o usuário escolha a opção 0 para sair
        do {
            System.out.println("\n##--POO Financial Services (POOFS)--##");
            System.out.println("| 1 - Criar/Editar Cliente    |");
            System.out.println("| 2 - Listar Clientes         |");
            System.out.println("| 3 - Criar/Editar Fatura     |");
            System.out.println("| 4 - Listar Faturas          |");
            System.out.println("| 5 - Visualizar Fatura       |");
            System.out.println("| 6 - Importar Faturas        |");
            System.out.println("| 7 - Exportar Faturas        |");
            System.out.println("| 8 - Exibir Estatísticas     |");
            System.out.println("| 0 - Sair                    |");
            System.out.println();
            System.out.print("Digite uma opção: ");
            valor = ler.nextInt();
            ler.nextLine(); // Consome a quebra de linha após o número da opção

            // Processa a opção escolhida
            switch (valor) {
                case 1:
                    // Cria ou edita um cliente
                    Cliente.criarEditarCliente(ler);
                    break;

                case 2:
                    // Lista todos os clientes registrados
                    Cliente.listarClientes();
                    break;

                case 3:
                    // Cria ou edita uma fatura
                    app.gereFatura.criarEditarFatura(ler);
                    break;

                case 4:
                    // Lista todas as faturas registradas
                    app.gereFatura.listarFaturas();
                    break;

                case 5:
                    // Solicita o número da fatura para visualização
                    System.out.print("Digite o número da fatura para visualizar: ");
                    int numeroFatura = ler.nextInt();
                    app.gereFatura.visualizarFatura(numeroFatura); // Exibe a fatura com o número informado
                    break;

                case 6:
                    // Solicita o caminho do arquivo para importar as faturas
                    System.out.print("Digite o caminho do arquivo para importar as faturas: ");
                    String caminhoImportar = ler.nextLine();
                    app.gereFatura.importarFaturas(caminhoImportar); // Importa as faturas do arquivo especificado
                    break;

                case 7:
                    // Solicita o caminho do arquivo para exportar as faturas
                    System.out.print("Digite o caminho do arquivo para exportar as faturas: ");
                    String caminhoExportar = ler.nextLine();
                    app.gereFatura.exportarFaturas(caminhoExportar); // Exporta as faturas para o arquivo especificado
                    break;

                case 8:
                    // Chama o método para exibir as estatísticas
                    Estatisticas.exibirEstatisticas();
                    break;

                case 0:
                    // Grava os dados no arquivo e encerra o programa
                    app.gereFicheiro.gravarDados("ficheiro.txt");
                    System.out.println("Saindo... Obrigado por utilizar o POOFS!");
                    break;

                default:
                    // Informa ao usuário caso a opção escolhida não seja válida
                    System.out.println("Opção inválida! Tente novamente.");
            }
        } while (valor != 0); // O programa continuará até o usuário escolher sair

        ler.close(); // Fecha o scanner após o término da aplicação
    }
}
