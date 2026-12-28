"""

"""

import matplotlib.pyplot as plt
import matplotlib.colors as clr
import numpy as np
import time

DEBUG_SHOW_IMG = True
DEBUG_SHOW_SUBMATRIX = False
DEBUG_TIMING = False

CM_RED = clr.LinearSegmentedColormap.from_list("red", [(0, 0, 0), (1, 0, 0)], N = 256)
CM_GREEN = clr.LinearSegmentedColormap.from_list("green", [(0, 0, 0), (0, 1, 0)], N = 256)
CM_BLUE = clr.LinearSegmentedColormap.from_list("blue", [(0, 0, 0), (0, 0, 1)], N = 256)
CM_GREY = clr.LinearSegmentedColormap.from_list("blue", [(0, 0, 0), (1, 1, 1)], N = 256)

T_YCBCR = np.array([
    [ 0.299,     0.587,     0.114], 
    [-0.168736, -0.331264,  0.5], 
    [ 0.5,      -0.418688, -0.081312]
]) # matriz de conversão de RGB para YCbCr

T_RGB = np.linalg.inv(T_YCBCR) # matriz de conversão de YCbCr para RGB

Q_Y = np.array([
    [  16,  11,  10,  16,  24,  40,  51,  61 ],
    [  12,  12,  14,  19,  26,  58,  60,  55 ],
    [  14,  13,  16,  24,  40,  57,  69,  56 ],
    [  14,  17,  22,  29,  51,  87,  80,  62 ],
    [  18,  22,  37,  56,  68, 109, 103,  77 ],
    [  24,  35,  55,  64,  81, 104, 113,  92 ],
    [  49,  64,  78,  87, 103, 121, 120, 101 ],
    [  72,  92,  95,  98, 112, 100, 103,  99 ]
], dtype = np.uint8) # matriz de quantização Y

Q_CBCR = np.array([
    [ 17, 18, 24, 47, 99, 99, 99, 99 ],
    [ 18, 21, 26, 66, 99, 99, 99, 99 ],
    [ 24, 26, 56, 99, 99, 99, 99, 99 ],
    [ 47, 66, 99, 99, 99, 99, 99, 99 ],
    [ 99, 99, 99, 99, 99, 99, 99, 99 ],
    [ 99, 99, 99, 99, 99, 99, 99, 99 ],
    [ 99, 99, 99, 99, 99, 99, 99, 99 ],
    [ 99, 99, 99, 99, 99, 99, 99, 99 ]
], dtype = np.uint8) # matriz de quantização CbCr

def show_img(img, title, color_map = None):
    plt.figure()
    plt.imshow(img, color_map)
    plt.axis('off')
    plt.title(title)
    if (DEBUG_SHOW_IMG):
        plt.show()
    else:
        plt.close()

def show_submatrix(matrix, i, j, dim, force_show = False):
    nd = matrix.ndim
    if (nd == 2):
        submatrix = matrix[i:i+dim, j:j+dim]
    elif (nd == 3):
        submatrix = matrix[i:i+dim, j:j+dim, 0]
    if (DEBUG_SHOW_SUBMATRIX or force_show):
        print(submatrix)
    return submatrix

def clamp(x, min, max):
    if (x < min):
        return min
    elif (x > max):
        return max
    return x

def get_quantization_matrix(qf):
    qf = clamp(qf, 10, 100)

    if (qf >= 50):
        sf = (100 - qf) / 50
    else:
        sf = 50 / qf

    if (sf > 0):
        q_y = Q_Y * sf
        q_y = np.round(q_y)
        q_y = np.clip(q_y, 1, 255)
        q_y = np.astype(q_y, np.uint8)
        q_cbcr = Q_CBCR * sf
        q_cbcr = np.round(q_cbcr)
        q_cbcr = np.clip(q_cbcr, 1, 255)
        q_cbcr = np.astype(q_cbcr, np.uint8)
    else:
        q_y = np.ones((8, 8), dtype = np.uint8)
        q_cbcr = q_y

    return q_y, q_cbcr


class Timer:
    def __init__(self, name = "Timer"):
        self.name = name
        self.start_time = None
        self.stop_time = None
        self.elapsed_time = None
        self.start()

    def __exit__(self, exc_type, exc_val, exc_tb):
        self.stop()

    def __del__(self):
        self.stop()

    def start(self):
        self.start_time = time.perf_counter()

    def stop(self):
        if (not DEBUG_TIMING):
            return
        
        if (self.start_time is None):
            self.start_time = time.perf_counter()
        self.stop_time = time.perf_counter()
        self.elapsed_time = self.stop_time - self.start_time
        print(f"[{self.name}] Execution time: {self.elapsed_time:.6f} seconds")