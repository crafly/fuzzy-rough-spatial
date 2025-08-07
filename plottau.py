import numpy as np
import matplotlib.pyplot as plt
import matplotlib as mpl
import sys
mpl.rcParams['text.usetex'] = True
plt.rc('font',family='Times New Roman')


if __name__ == "__main__":
    data = np.loadtxt(sys.argv[1],skiprows=0,delimiter=',')[:,0]
    print(data)
    for i in range(data.shape[0]-1):
        data[i]=data[i]-data[i+1]
    print(data)
    fig = plt.figure(figsize=(6,3.7))
    ax = fig.add_subplot(111)
    ax.plot(data[0:10],'ks-')
    ax.set_xticks([0,1,2,3,4,5,6,7,8,9])
    ax.set_xticklabels(["1 km","1.5 km","2 km","2.5 km","3 km","3.5 km","4 km","4.5 km","5 km","5.5 km"])
    #ax.set_xticklabels(["100 km","150 km","200 km","250 km","300 km","350 km","400 km","450 km","500 km","550 km"])
    ax.set_xlabel(r"Distance tolerance $\tau$",fontsize=12)
    ax.set_ylabel(r"Difference between $\overline{\gamma}$",fontsize=12)
    a=np.ma.masked_where(data[0:10]!=0.00053622,data[0:10])
    a[3]=data[3]
    ax.plot(a[0:10],'rs-')
    plt.savefig(sys.argv[1]+".eps")
