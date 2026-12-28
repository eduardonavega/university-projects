package Projeto;

import java.util.Scanner;

/**
 * Classe responsável por validar diversos inputs fornecidos pelo usuário.
 * Esta classe contém métodos para validar informações como nome, número de contribuinte,
 * localização, número da fatura, quantidade de produtos, entre outros.
 */
public class Validacoes {

    /**
     * Valida o nome do cliente.
     * O nome não pode ser vazio nem conter números.
     *
     * @param ler O objeto Scanner utilizado para capturar a entrada do usuário.
     * @return O nome do cliente validado.
     */
    public static String validarNomeCliente(Scanner ler) {
        String nome;
        while (true) {
            System.out.print("Digite o nome do cliente: ");
            nome = ler.nextLine().trim();
            if (!nome.equals("0") && (nome.isEmpty() || nome.matches(".*\\d.*"))) {
                System.out.println("Erro: O nome não pode ser vazio ou conter números. Tente novamente.");
            } else {
                break;
            }
        }
        return nome;
    }

    /**
     * Valida o nome do produto.
     * O nome do produto não pode ser vazio nem conter números.
     *
     * @param ler O objeto Scanner utilizado para capturar a entrada do usuário.
     * @return O nome do produto validado.
     */
    public static String validarNomeProduto(Scanner ler) {
        String nomeProduto;
        while (true) {
            System.out.print("Digite o nome do produto (ou '0' para finalizar): ");
            nomeProduto = ler.nextLine().trim();

            // Verifica se o nome está vazio ou contém números
            if (nomeProduto.isEmpty()) {
                System.out.println("Erro: O nome do produto não pode ser vazio. Tente novamente.");
            } else if (!nomeProduto.equals("0") && nomeProduto.matches(".*\\d.*")) {
                System.out.println("Erro: O nome do produto não pode conter números. Tente novamente.");
            } else {
                break;  // Sai do loop se o nome for válido
            }
        }
        return nomeProduto;
    }

    /**
     * Valida o número de contribuinte.
     * O número de contribuinte deve ter exatamente 9 dígitos numéricos.
     *
     * @param ler O objeto Scanner utilizado para capturar a entrada do usuário.
     * @return O número de contribuinte validado.
     */
    public static String validarContribuinte(Scanner ler) {
        String contribuinte;
        while (true) {
            System.out.print("Digite o número de contribuinte (9 dígitos): ");
            contribuinte = ler.nextLine().trim();
            if (contribuinte.equals("0") || contribuinte.matches("\\d{9}")) {
                break;
            } else {
                System.out.println("Erro: O número de contribuinte deve ter exatamente 9 dígitos numéricos.");
            }
        }
        return contribuinte;
    }

    /**
     * Valida a localização do cliente.
     * O valor de localização deve ser um dos três valores: "1" (Continente), "2" (Madeira), "3" (Açores).
     *
     * @param ler O objeto Scanner utilizado para capturar a entrada do usuário.
     * @return A localização do cliente validada.
     */
    public static String validarLocalizacao(Scanner ler) {
        String localizacao;
        while (true) {
            System.out.println("Escolha a localização do cliente:");
            System.out.println("1 - Portugal Continental");
            System.out.println("2 - Madeira");
            System.out.println("3 - Açores");
            localizacao = ler.nextLine().trim();
            if (localizacao.equals("1")) {
                return "Continente";
            } else if (localizacao.equals("2")) {
                return "Madeira";
            } else if (localizacao.equals("3")) {
                return "Açores";
            } else {
                System.out.println("Erro: Localização inválida. Tente novamente.");
            }
        }
    }

    /**
     * Função para validar a resposta do usuário para as opções 'S' (sim) ou 'N' (não).
     * A resposta deve ser 'S' ou 'N', e a validação é feita sem diferenciar maiúsculas de minúsculas.
     *
     * @param ler O objeto Scanner utilizado para capturar a entrada do usuário.
     * @return A resposta validada, que será 'S' ou 'N'.
     */
    public static String validarSimNao(Scanner ler) {
        String resposta;
        while (true) {
            resposta = ler.nextLine().trim().toUpperCase();
            if (resposta.equals("S") || resposta.equals("N")) {
                break;  // Sai do loop se a resposta for 'S' ou 'N'
            } else {
                System.out.println("Resposta inválida. Digite 'S' para sim ou 'N' para não.");
            }
        }
        return resposta;
    }

    /**
     * Função para validar o número da fatura.
     * O número da fatura deve ser um número inteiro positivo e único.
     *
     * @param ler O objeto Scanner utilizado para capturar a entrada do usuário.
     * @return O número da fatura validado.
     */
    public static int validarFatura(Scanner ler) {
        int numeroFatura;

        while (true) {
            System.out.println("Digite o número da fatura:");

            // Verifica se o input é um número inteiro
            if (ler.hasNextInt()) {
                numeroFatura = ler.nextInt();
                ler.nextLine(); // Consome a quebra de linha

                // Valida se o número da fatura é positivo e se já não existe
                if (numeroFatura > 0) {
                    break; // Sai do loop se o número for válido e não existe
                } else {
                    System.out.println("Número de fatura inválido. Tente novamente. O número deve ser positivo.");
                }
            } else {
                System.out.println("Erro: O número da fatura deve ser um número inteiro.");
                ler.nextLine(); // Consome a linha atual para evitar o loop infinito
            }
        }

        return numeroFatura; // Retorna o número de fatura validado
    }

    /**
     * Método para validar a quantidade de um produto.
     * A quantidade deve ser um número inteiro positivo.
     *
     * @param ler O objeto Scanner utilizado para capturar a entrada do usuário.
     * @return A quantidade do produto validada.
     */
    public static int validarQuantidade(Scanner ler) {
        int quantidade;
        while (true) {
            System.out.print("Digite a quantidade do produto: ");

            // Verifica se a entrada é um número inteiro
            if (ler.hasNextInt()) {
                quantidade = ler.nextInt();
                ler.nextLine(); // Consome a quebra de linha

                // Valida se a quantidade é positiva
                if (quantidade > 0) {
                    break; // Sai do loop se a quantidade for válida
                } else {
                    System.out.println("Erro: A quantidade deve ser um número positivo. Tente novamente.");
                }
            } else {
                System.out.println("Erro: A quantidade deve ser um número inteiro. Tente novamente.");
                ler.nextLine(); // Consome a linha para evitar o loop infinito
            }
        }
        return quantidade; // Retorna a quantidade validada
    }
}
