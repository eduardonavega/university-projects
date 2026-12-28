import sys
import os
import matplotlib.pyplot as plt
import numpy as np
import cv2
from encoder import encoder, split_rgb, convert_to_ycbcr
from decoder import decoder
import utils
import config

# Lista de imagens a serem processadas
image_filenames = ["airport.bmp", "geometric.bmp", "nature.bmp"]
qualities = [75, 50, 25]

def save_compressed_images(img, filename):
    """Salva imagens comprimidas em diferentes qualidades e retorna os tamanhos."""
    sizes = {}
    
    for q in qualities:
        output_filename = f"{filename}_q{q}.jpg"
        img_bgr = cv2.cvtColor(img.astype(np.uint8), cv2.COLOR_RGB2BGR)  # Converter para BGR para OpenCV
        cv2.imwrite(output_filename, img_bgr, [cv2.IMWRITE_JPEG_QUALITY, q])
        sizes[q] = os.path.getsize(output_filename) / 1024  # Tamanho em KB

    return sizes

def compute_compression_rate(original_size, compressed_sizes):
    """Calcula a taxa de compressão."""
    return {q: 100 * (1 - size / original_size) for q, size in compressed_sizes.items()}

def process_image(filepath):
    """Processa uma única imagem e retorna os tamanhos e taxas de compressão."""
    img = plt.imread(filepath)
    
    # Tamanho original do ficheiro
    original_size = os.path.getsize(filepath) / 1024  # Em KB

    # Codificação e decodificação da imagem (para simular a compressão JPEG)
    y, cb, cr = encoder(img)
    height, width, _ = img.shape
    img_rec = decoder(y, cb, cr, height, width)

    # Salvar imagens comprimidas
    compressed_sizes = save_compressed_images(img_rec, os.path.splitext(filepath)[0])

    # Calcular taxas de compressão
    compression_rates = compute_compression_rate(original_size, compressed_sizes)

    return original_size, compressed_sizes, compression_rates

def main():
    # Diretório base (ajustar conforme necessário)
    base_dir = os.path.dirname(os.path.abspath(__file__))
    
    # Dicionários para armazenar resultados
    original_sizes = {}
    compressed_sizes_all = {}
    compression_rates_all = {}

    filenames = [os.path.abspath(path) for path in sys.argv[1:]] or image_filenames

    for filename in filenames:
        filepath = os.path.join(base_dir, filename)
        original_size, compressed_sizes, compression_rates = process_image(filepath)
        
        original_sizes[filename] = original_size
        compressed_sizes_all[filename] = compressed_sizes
        compression_rates_all[filename] = compression_rates

    # Exibir tabela 1 (Tamanhos das imagens)
    print("\nTabela 1 - Tamanho das imagens com e sem compressão (KB):")
    print(f"{'Imagem':<15}{'Original':<10}{'75%':<10}{'50%':<10}{'25%':<10}")
    for filename in filenames:
        sizes = compressed_sizes_all[filename]
        print(f"{os.path.basename(filename):<15}{original_sizes[filename]:<10.2f}{sizes[75]:<10.2f}{sizes[50]:<10.2f}{sizes[25]:<10.2f}")

    # Exibir tabela 2 (Taxas de compressão)
    print("\nTabela 2 - Taxas de compressão (%):")
    print(f"{'Imagem':<15}{'75%':<10}{'50%':<10}{'25%':<10}")
    for filename in filenames:
        rates = compression_rates_all[filename]
        print(f"{os.path.basename(filename):<15}{rates[75]:<10.2f}{rates[50]:<10.2f}{rates[25]:<10.2f}")

if __name__ == "__main__":
    main()
