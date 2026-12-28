"""

"""

import matplotlib.pyplot as plt
import matplotlib.colors as clr
from scipy.fftpack import dct
import numpy as np
import cv2
import utils
import config

def split_rgb(img):
    r = img[:, :, 0]
    g = img[:, :, 1]
    b = img[:, :, 2]
    return r, g, b

def add_padding(channel):
    timer = utils.Timer("encoder::add_padding()")

    nl, nc = channel.shape
    rl = 32 - nl % 32 # n de linhas a repetir
    rc = 32 - nc % 32 # n de colunas a repetir
    
    if (rl > 0):
        pad_line = np.array([channel[-1, :]])
        vstack = np.repeat(pad_line, rl, axis = 0)
        channel = np.vstack((channel, vstack))
    
    if (rc > 0):
        pad_column = channel[:, [-1]]
        hstack = np.repeat(pad_column, rc, axis = 1)
        channel = np.hstack((channel, hstack))

    return channel

def convert_to_ycbcr(red, green, blue):
    timer = utils.Timer("encoder::convert_to_ycbcr()")
    
    img = np.stack((red, green, blue), axis = 2)
    ycbcr_img = np.dot(img, utils.T_YCBCR.T)
    ycbcr_img[:, :, 1:3] = ycbcr_img[:, :, 1:3] + 128
    y = ycbcr_img[:, :, 0]
    cb = ycbcr_img[:, :, 1]
    cr = ycbcr_img[:, :, 2]
    return y, cb, cr

def downsample(y, cb, cr, interp = cv2.INTER_LINEAR):
    timer = utils.Timer("encoder::downsample()")

    fx_cr, fy_cr, fx_cb, fy_cb = config.get_downsample_factors()
    cb_d = cv2.resize(cb, (0, 0), fx = fx_cb, fy = fy_cb, interpolation = interp)
    cr_d = cv2.resize(cr, (0, 0), fx = fx_cr, fy = fy_cr, interpolation = interp)
    return y, cb_d, cr_d

def apply_dct(y, cb, cr):
    timer = utils.Timer("encoder::apply_dct()")

    y_dct = dct(dct(y, norm='ortho').T, norm='ortho').T
    cb_dct = dct(dct(cb, norm='ortho').T, norm = 'ortho').T
    cr_dct = dct(dct(cr, norm='ortho').T, norm = 'ortho').T

    return y_dct, cb_dct, cr_dct

def apply_dct_blocks(channel, block_size = 8):
    timer = utils.Timer("encoder::apply_dct_blocks()")

    for i in range(0, channel.shape[0], block_size):
        for j in range(0, channel.shape[1], block_size):
            block = channel[i:i+block_size, j:j+block_size]
            block = dct(dct(block, norm='ortho').T, norm='ortho').T
            channel[i:i+block_size, j:j+block_size] = block

    return channel

def apply_quantization(channel, q_matrix, block_size = 8):
    timer = utils.Timer("encoder::apply_quantization()")

    for i in range(0, channel.shape[0], block_size):
        for j in range(0, channel.shape[1], block_size):
            block = channel[i:i+block_size, j:j+block_size]
            block = np.divide(block, q_matrix)
            block = np.round(block)
            channel[i:i+block_size, j:j+block_size] = block

    return channel

def encode_dpcm(channel, block_size = 8):
    timer = utils.Timer("encoder::encode_dpcm()")

    prev = 0
    for i in range(0, channel.shape[0], block_size):
        for j in range(0, channel.shape[1], block_size):
            p = channel[i, j]
            channel[i, j] = p - prev
            prev = p

    return channel

def encoder(img):
    timer = utils.Timer("encoder::encoder()")

    # 3. separar a imagem nos canais RGB
    red, green, blue = split_rgb(img)

    # 4. adicionar padding
    red = add_padding(red)
    green = add_padding(green)
    blue = add_padding(blue)
    	
    print("R [8:16, 8:16]")
    utils.show_submatrix(red, 8, 8, 8, True)

    utils.show_img(red, 'Red', utils.CM_RED)
    utils.show_img(green, 'Green', utils.CM_GREEN)
    utils.show_img(blue, 'Blue', utils.CM_BLUE)

    # 5. converter para o modelo de cor YCbCr
    y, cb, cr = convert_to_ycbcr(red, green, blue)

    print("Y [8:16, 8:16]")
    utils.show_submatrix(y, 8, 8, 8, True)
    print("Cb [8:16, 8:16]")
    utils.show_submatrix(cb, 8, 8, 8, True)

    utils.show_img(y, 'Y', utils.CM_GREY)
    utils.show_img(cb, 'Cb', utils.CM_GREY)
    utils.show_img(cr, 'Cr', utils.CM_GREY)

    # 6. sub-amostragem
    y_d, cb_d, cr_d = downsample(y, cb, cr, config.INTERP_METHOD)

    print("Cb_D [8:16, 8:16]")
    utils.show_submatrix(cb_d, 8, 8, 8, True);

    utils.show_img(y_d, 'Y_d', utils.CM_GREY)
    utils.show_img(cb_d, 'Cb_d', utils.CM_GREY)
    utils.show_img(cr_d, 'Cr_d', utils.CM_GREY)

    # 7-1. transformada de coseno discreta
    y_dct, cb_dct, cr_dct = apply_dct(y_d, cb_d, cr_d)

    utils.show_img(np.log10(abs(y_dct)+0.0001), 'Y_DCT', utils.CM_GREY)
    utils.show_img(np.log10(abs(cb_dct)+0.0001), 'Cb_DCT', utils.CM_GREY)
    utils.show_img(np.log10(abs(cr_dct)+0.0001), 'Cr_DCT', utils.CM_GREY)

    # 7-2. transformada de coseno discreta em blocos
    yb_dct = apply_dct_blocks(y_d, config.DCT_BLOCK_SIZE)
    cbb_dct = apply_dct_blocks(cb_d, config.DCT_BLOCK_SIZE)
    crb_dct = apply_dct_blocks(cr_d, config.DCT_BLOCK_SIZE)

    utils.show_img(np.log10(abs(yb_dct)+0.0001), f"Yb_DCT{config.DCT_BLOCK_SIZE}x{config.DCT_BLOCK_SIZE}", utils.CM_GREY)
    utils.show_img(np.log10(abs(cbb_dct)+0.0001), f"Cbb_DCT{config.DCT_BLOCK_SIZE}x{config.DCT_BLOCK_SIZE}", utils.CM_GREY)
    utils.show_img(np.log10(abs(crb_dct)+0.0001), f"Crb_DCT{config.DCT_BLOCK_SIZE}x{config.DCT_BLOCK_SIZE}", utils.CM_GREY)

    print("Yb_DCT8x8 [8:16, 8:16]")
    utils.show_submatrix(yb_dct, 8, 8, 8, True)

    # 8. quantização
    q_y, q_cbcr = utils.get_quantization_matrix(config.QF)
    y_q = apply_quantization(yb_dct, q_y, config.DCT_BLOCK_SIZE)
    cb_q = apply_quantization(cbb_dct, q_cbcr, config.DCT_BLOCK_SIZE)
    cr_q = apply_quantization(crb_dct, q_cbcr, config.DCT_BLOCK_SIZE)

    utils.show_img(np.log10(abs(y_q)+0.0001), "Yb_Q", utils.CM_GREY)
    utils.show_img(np.log10(abs(cb_q)+0.0001), "Cbb_Q", utils.CM_GREY)
    utils.show_img(np.log10(abs(cr_q)+0.0001), "Crb_Q", utils.CM_GREY)

    print("QY")
    utils.show_submatrix(q_y, 0, 0, 8, True);
    print("Yb_Q [8:16, 8:16]")
    utils.show_submatrix(y_q, 8, 8, 8, True)

    # 9. codificação DPCM dos coeficientes DC
    y_dpcm = encode_dpcm(y_q, config.DCT_BLOCK_SIZE)
    cb_dpcm = encode_dpcm(cb_q, config.DCT_BLOCK_SIZE)
    cr_dpcm = encode_dpcm(cr_q, config.DCT_BLOCK_SIZE)

    utils.show_img(np.log10(abs(y_dpcm)+0.0001), "Yb_DPCM", utils.CM_GREY)
    utils.show_img(np.log10(abs(cb_dpcm)+0.0001), "Cbb_DPCM", utils.CM_GREY)
    utils.show_img(np.log10(abs(cr_dpcm)+0.0001), "Crb_DPCM", utils.CM_GREY)

    print("Yb_DPCM [8:16, 8:16]")
    utils.show_submatrix(y_dpcm, 8, 8, 8, True)

    return y_dpcm, cb_dpcm, cr_dpcm