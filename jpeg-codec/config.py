"""

"""

import cv2

QF = 75 # 10-100 -> 25, 50, 75, 100
DOWNSAMPLE_Y = 4  # 4
DOWNSAMPLE_CR = 2 # 1, 2, 4
DOWNSAMPLE_CB = 2 # 0, 1, 2, 4, onde 0 significa aplicar o mesmo fator de escala na horizontal e vertical no Cr e Cb
INTERP_METHOD = cv2.INTER_LINEAR # existe uma métrica quantitativa de erro
DCT_BLOCK_SIZE = 8

def get_downsample_factors():
    fx_cr = DOWNSAMPLE_CR / DOWNSAMPLE_Y
    if (DOWNSAMPLE_CB > 0):
        fy_cr = 1
        fx_cb = DOWNSAMPLE_CB / DOWNSAMPLE_Y
        fy_cb = 1
    else:
        fy_cr = fx_cr
        fx_cb = fx_cr
        fy_cb = fx_cr
    return fx_cr, fy_cr, fx_cb, fy_cb

def get_upsample_factors():
    fx_cr, fy_cr, fx_cb, fy_cb = get_downsample_factors()
    fx_cr = 1 / fx_cr 
    fy_cr = 1 / fy_cr 
    fx_cb = 1 / fx_cb 
    fy_cb = 1 / fy_cb 
    return fx_cr, fy_cr, fx_cb, fy_cb