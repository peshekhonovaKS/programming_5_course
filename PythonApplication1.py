import matplotlib
import numpy as np 
import matplotlib.pyplot as plt  
import subprocess
import os
import time
import webbrowser

matplotlib.use('agg')


file_path0="C:/Users/peshe/AppData/Local/SageMath 9.3/dannye.txt"
with open(file_path0,'r') as file:

#with open('dannye.txt', 'r') as file:

    lines = file.readlines()


E = float(lines[0].split()[0]) 
J = float(lines[1].split()[0]) 
M = float(lines[2].split()[0]) 
k = float(lines[3].split()[0]) 
q_a = float(lines[4].split()[0]) 
q_b = float(lines[5].split()[0]) 
P = float(lines[6].split()[0]) 

x1= float(lines[8].split()[0])
x2_k= float(lines[9].split()[0])
x3= float(lines[10].split()[0])
x4= float(lines[11].split()[0])
x5= float(lines[12].split()[0])
x6_p= float(lines[13].split()[0])
a= float(lines[14].split()[0])
b= float(lines[15].split()[0])

file.close()


def cm_to_inch(value): 
    return value/2.54
fig=plt.figure(figsize=(cm_to_inch(30),cm_to_inch(25))) 
fig.tight_layout(pad=10.0)
ax1=fig.add_subplot(511)
ax2=fig.add_subplot(512)
ax3=fig.add_subplot(513)
ax4=fig.add_subplot(514)
ax5=fig.add_subplot(515)
plt.subplots_adjust(hspace=0.5)
ax1.set_title('shema',fontsize=10,fontweight="bold")
#ax1.set_xlim(left=0)
ax2.set_title('Q',fontsize=10,fontweight="bold")
ax3.set_title('M',fontsize=10,fontweight="bold")
ax4.set_title('teta',fontsize=10,fontweight="bold")
ax5.set_title('w',fontsize=10,fontweight="bold")



#ax1.scatter(x1,0,color='pink',label="R")
ax1.scatter(x1,0,color='black',label="R")
ax1.scatter(x3,0,color='black')
ax1.scatter(x4,0,color='black')
ax1.scatter(x5,0,color='black')
ax1.scatter(x2_k,0,color='red',label="R2_k")
ax1.scatter(0,0,color='blue',label="M")
ax1.scatter(x6_p,0,color='yellow',label="P")
ax1.plot([a,b],[0,0],color='green',label="q")
ax1.legend(loc='upper center',ncol=5) 
ax1.set_xticks(range(26))



ax1.set_xlim(left=0)
ax1.set_xlim(right=25)
ax1.minorticks_on()
ax1.grid(which='major', color = '#444', linewidth = 0.5)
ax1.grid(which='minor', color='#aaa', ls=':')

x = np.genfromtxt('x.txt')#mke
Q = np.genfromtxt('Q.txt')
M = np.genfromtxt('M.txt')
teta = np.genfromtxt('Teta.txt')
w=np.genfromtxt('W.txt')

'''file_path1="C:/Users/peshe/AppData/Local/SageMath 9.3/file1.txt"
with open(file_path1,'r') as f:
    x1 = np.genfromtxt(f)
f.close()

file_path2="C:/Users/peshe/AppData/Local/SageMath 9.3/file2.txt"
with open(file_path2,'r') as f:
    Q1 = np.genfromtxt(f)
f.close()

file_path3="C:/Users/peshe/AppData/Local/SageMath 9.3/file3.txt"
with open(file_path3,'r') as f:
    M1 = np.genfromtxt(f)
f.close()

file_path5="C:/Users/peshe/AppData/Local/SageMath 9.3/file5.txt"
with open(file_path5,'r') as f:
    w1 = np.genfromtxt(f)
f.close()

file_path4="C:/Users/peshe/AppData/Local/SageMath 9.3/file4.txt"
with open(file_path4,'r') as f:
    teta1 = np.genfromtxt(f)
f.close()'''
x1 = np.genfromtxt('file1.txt')#Sage
Q1 = np.genfromtxt('file2.txt')
M1 = np.genfromtxt('file3.txt')
teta1 = np.genfromtxt('file4.txt')
w1=np.genfromtxt('file5.txt')

ax2.plot(x,Q,linewidth=3,color='red',label="Q_mke")
ax2.plot(x1,Q1,linewidth=1.5,color='black',label="Q_sage")
ax2.legend() 
#ax2.grid()
ax2.set_xlim(left=0)
ax2.set_xlim(right=25)
ax2.minorticks_on()
ax2.grid(which='major', color = '#444', linewidth = 0.5)
ax2.grid(which='minor', color='#aaa', ls=':')
ax2.set_xticks(range(26))


 
#ax3.grid()
ax3.set_xlim(left=0)
ax3.set_xlim(right=25)
ax3.minorticks_on()
ax3.grid(which='major', color = '#444', linewidth = 0.5)
ax3.grid(which='minor', color='#aaa', ls=':')
ax3.plot(x,M,linewidth=3,color='red',label="M_mke")
ax3.plot(x1,M1,linewidth=1.5,color='black',label="M_sage")
ax3.legend()
ax3.set_xticks(range(26))


#ax4.grid()
ax4.set_xlim(left=0)
ax4.set_xlim(right=25)
ax4.minorticks_on()
ax4.grid(which='major', color = '#444', linewidth = 0.5)
ax4.grid(which='minor', color='#aaa', ls=':')
ax4.plot(x,teta,linewidth=3,color='red',label="teta_mke")
ax4.plot(x1,teta1,linewidth=1.5,color='black',label="teta_sage")
ax4.legend() 
ax4.set_xticks(range(26))



#ax5.grid()
ax5.set_xlim(left=0)
ax5.set_xlim(right=25)
ax5.minorticks_on()
ax5.grid(which='major', color = '#444', linewidth = 0.5)
ax5.grid(which='minor', color='#aaa', ls=':')
ax5.plot(x,w,linewidth=3,color='red',label="w_mke")
ax5.plot(x1,w1,linewidth=1.5,color='black',label="w_sage")
ax5.legend() 
ax5.set_xticks(range(26))
plt.savefig('plot.png')
#plt.show



webbrowser.open(r"C:\Users\peshe\AppData\Local\SageMath 9.3\plot.png")






