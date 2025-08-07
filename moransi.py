import geopandas as gpd
import pysal
from libpysal.weights.contiguity import Queen
from esda.moran import Moran
import numpy as np
import sys
 
if __name__ == "__main__":
    # 加载地理数据
    data = gpd.read_file(sys.argv[1])
    value=np.loadtxt(sys.argv[2],dtype=np.float32)
    value=(value-value.min())/(value.max()-value.min())
    w = Queen.from_dataframe(data)
    w.transform = 'r'
    moran = Moran(value,w)
    print('%.4f'%moran.I)
    #print('%.4f %.4f'%moran.I, moran.p_rand)
