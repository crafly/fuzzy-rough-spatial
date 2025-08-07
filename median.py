import numpy as np
import sys

if __name__ == "__main__":
    a=np.loadtxt(sys.argv[1])
    print('%.4f'%np.median(a))
