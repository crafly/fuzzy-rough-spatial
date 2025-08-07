import pandas as pd
import numpy as np
import sys

data=np.loadtxt(sys.argv[1],delimiter=",")
no_intervals=5

res=data[:,0].astype(np.int)

for i in range(data.shape[1]-2):
    col=i+1
    cut_res=pd.cut(data[:,col],no_intervals)
    res=np.row_stack((res,cut_res.codes))

res=np.row_stack((res,data[:,data.shape[1]-1]))
np.savetxt(sys.argv[1]+".dis",res.T,fmt="%.9f",delimiter=",")

'''
from mdlp import MDLP
import sys
import numpy as np
fn=sys.argv[1]
outfn=sys.argv[2]
data=np.loadtxt(fn,delimiter=",")
X=data[:,1:-1]
y=data[:,-1].astype(np.int)
mdlp = MDLP()
conv_X = mdlp.fit_transform(X, y)
out_file = open(outfn, 'w')
for i in range(conv_X.shape[0]):
    print("%d"%(i+1),sep=',',end='',file=out_file)
    print(",",end='',file=out_file)
    for j in range(conv_X.shape[1]):
        print("%d"%(conv_X[i,j]),sep=',',end='',file=out_file)
        print(",",end='',file=out_file)
    print("%d"%(y[i]),sep=',',file=out_file)
'''
