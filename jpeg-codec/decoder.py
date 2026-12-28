"""

"""

import numpy as np
from scipy.fftpack import idct
import cv2
import utils
import config

def remove_padding(channel, height, width):
    timer = utils.Timer("decoder::remove_padding()")

    channel = channel[0:height, 0:width]
    return channel

def convert_to_rgb(y, cb, cr):
    timer = utils.Timer("decoder::convert_to_rgb()")

    cb[:, :] = cb[:, :] - 128
    cr[:, :] = cr[:, :] - 128
    img = np.stack((y, cb, cr), axis = 2)
    rgb_img = np.dot(img, utils.T_RGB.T)
    rgb_img = np.round(rgb_img)
    rgb_img = np.clip(rgb_img, 0, 255)
    rgb_img = rgb_img.astype(np.uint8)
    return rgb_img

def upsample(y, cb, cr, interp = cv2.INTER_LINEAR):
    timer = utils.Timer("decoder::upsample()")

    fx_cr, fy_cr, fx_cb, fy_cb = config.get_upsample_factors()
    cb_u = cv2.resize(cb, (0, 0), fx = fx_cb, fy = fy_cb, interpolation = interp)
    cr_u = cv2.resize(cr, (0, 0), fx = fx_cr, fy = fy_cr, interpolation = interp)
    return y, cb_u, cr_u

def apply_idct(y, cb, cr):
    timer = utils.Timer("decoder::apply_idct()")

    y_idct = idct(idct(y, norm='ortho').T, norm='ortho').T
    cb_idct = idct(idct(cb, norm='ortho').T, norm = 'ortho').T
    cr_idct = idct(idct(cr, norm='ortho').T, norm = 'ortho').T

    return y_idct, cb_idct, cr_idct

def apply_idct_blocks(channel, block_size = 8):
    timer = utils.Timer("decoder::apply_idct_blocks()")

    for i in range(0, channel.shape[0], block_size):
        for j in range(0, channel.shape[1], block_size):
            block = channel[i:i+block_size, j:j+block_size]
            block = idct(idct(block, norm='ortho').T, norm='ortho').T
            channel[i:i+block_size, j:j+block_size] = block

    return channel

def revert_quantization(channel, q_matrix, block_size = 8):
    timer = utils.Timer("decoder::revert_quantization()")

    for i in range(0, channel.shape[0], block_size):
        for j in range(0, channel.shape[1], block_size):
            block = channel[i:i+block_size, j:j+block_size]
            block = np.multiply(block, q_matrix)
            block = np.round(block)
            channel[i:i+block_size, j:j+block_size] = block

    return channel

def decode_dpcm(channel, block_size = 8):
    timer = utils.Timer("decoder::decode_dpcm()")

    prev = 0
    for i in range(0, channel.shape[0], block_size):
        for j in range(0, channel.shape[1], block_size):
            channel[i, j] = channel[i, j] + prev
            prev = channel[i, j]

    return channel

def decoder(y, cb, cr, height, width):
    timer = utils.Timer("decoder::decoder()")

    # 9. descoficação DPCM dos coeficientes DC
    y_idpcm = decode_dpcm(y, config.DCT_BLOCK_SIZE)
    cb_idpcm = decode_dpcm(cb, config.DCT_BLOCK_SIZE)
    cr_idpcm = decode_dpcm(cr, config.DCT_BLOCK_SIZE)

    utils.show_img(np.log10(abs(y_idpcm)+0.0001), "Yb_iDPCM", utils.CM_GREY)
    utils.show_img(np.log10(abs(cb_idpcm)+0.0001), "Cbb_iDPCM", utils.CM_GREY)
    utils.show_img(np.log10(abs(cr_idpcm)+0.0001), "Crb_iDPCM", utils.CM_GREY)

    print("Yb_iDPCM [8:16, 8:16]")
    utils.show_submatrix(y_idpcm, 8, 8, 8, True)

    # 8. quantização
    q_y, q_cbcr = utils.get_quantization_matrix(config.QF)
    y_iq = revert_quantization(y_idpcm, q_y, config.DCT_BLOCK_SIZE)
    cb_iq = revert_quantization(cb_idpcm, q_cbcr, config.DCT_BLOCK_SIZE)
    cr_iq = revert_quantization(cr_idpcm, q_cbcr, config.DCT_BLOCK_SIZE)

    utils.show_img(np.log10(abs(y_iq)+0.0001), "Yb_iQ", utils.CM_GREY)
    utils.show_img(np.log10(abs(cb_iq)+0.0001), "Cbb_iQ", utils.CM_GREY)
    utils.show_img(np.log10(abs(cr_iq)+0.0001), "Crb_iQ", utils.CM_GREY)

    print("QY")
    utils.show_submatrix(q_y, 0, 0, 8, True)
    print("Yb_iQ [8:16, 8:16]")
    utils.show_submatrix(y_iq, 8, 8, 8, True)

    # 7. aplicar a inversa da transformada de coseno discreta em blocos
    y_idct = apply_idct_blocks(y_iq, config.DCT_BLOCK_SIZE)
    cb_idct = apply_idct_blocks(cb_iq, config.DCT_BLOCK_SIZE)
    cr_idct = apply_idct_blocks(cr_iq, config.DCT_BLOCK_SIZE)

    utils.show_img(np.log10(abs(y_idct)+0.0001), "Yb_iDCT", utils.CM_GREY)
    utils.show_img(np.log10(abs(cb_idct)+0.0001), "Cbb_iDCT", utils.CM_GREY)
    utils.show_img(np.log10(abs(cr_idct)+0.0001), "Crb_iDCT", utils.CM_GREY)

    print("Y_iDCT [8:16, 8:16]")
    utils.show_submatrix(y_idct, 8, 8, 8, True)

    # 6. sobre-amostragem
    y, cb, cr = upsample(y_idct, cb_idct, cr_idct, config.INTERP_METHOD)

    utils.show_img(y, 'Y_upsampling', utils.CM_GREY)
    utils.show_img(cb, 'Cb_upsampling', utils.CM_GREY)
    utils.show_img(cr, 'Cr_upsampling', utils.CM_GREY)

    print("Cb_UP [8:16, 8:16]")
    utils.show_submatrix(cb, 8, 8, 8, True)

    # 5. conversão para o modelo de cor RGB
    rgb = convert_to_rgb(y, cb, cr)
    red = rgb[:, :, 0]
    green = rgb[:, :, 1]
    blue = rgb[:, :, 2]

    print("R_decoded [8:16, 8:16]")
    utils.show_submatrix(red, 8, 8, 8, True)

    # 4. remover o padding
    red = remove_padding(red, height, width)
    green = remove_padding(green, height, width)
    blue = remove_padding(blue, height, width)

    # 3. reconstrução da imagem
    nl, nc = red.shape
    img_rec = np.zeros((nl, nc, 3), dtype = np.uint8)
    img_rec[:, :, 0] = red
    img_rec[:, :, 1] = green
    img_rec[:, :, 2] = blue

    return img_rec