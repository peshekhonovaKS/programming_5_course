import os
import subprocess

import numpy as np #работа с массивами данных
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt  #для графиков переименовываем в plt для удобства


with open('dannye.txt', 'r') as file:
# Читаем все строки из файла
    lines = file.readlines()

# Извлекаем первое число из каждой строки
E_ = float(lines[0].split()[0]) #первое число из первой строки
J_ = float(lines[1].split()[0]) #первое число из второй строки
M_ = float(lines[2].split()[0]) 
k_ = float(lines[3].split()[0]) 
q_a_ = float(lines[4].split()[0]) 
q_b_ = float(lines[5].split()[0]) 
P_ = float(lines[6].split()[0]) 	


x1_= float(lines[8].split()[0])
x2_k_= float(lines[9].split()[0])
x3_= float(lines[10].split()[0])
x4_= float(lines[11].split()[0])
x5_= float(lines[12].split()[0])
x6_p_= float(lines[13].split()[0])
a_= float(lines[14].split()[0])
b_= float(lines[15].split()[0])

file.close()

# Выводим значения переменных
#print("E =", E_)
#print("J =", J)
#print("M =", M)
#print("k =", k)
#print("q_a =", q_a)
#print("q_b =", q_b)
#print("P =", P)




w0, teta0, R1, R2_k, R3, R4, R5, x,x1,x2_k,x3,x4,x5,x6_p,a,b,E,J,M,k,q_a,q_b,P= var('w0,teta0, R1, R2_k, R3, R4, R5, x,x1,x2_k,x3,x4,x5,x6_p,a,b,E,J,M,k,q_a,q_b,P') 
#R2_k=k*w

r = (q_b - q_a) / (b - a)
w = w0 + teta0 * x + 1 / (E * J) * ( M * (x)^2 / 2 +  heaviside(x - x1) * R1 * (x - x1)^3 / 6 + 
   heaviside(x - x2_k) * R2_k * (x - x2_k)^3 / 6  +  heaviside(x - x3) * R3 * (x-x3)^3 / 6 + 
   heaviside(x - x4) * R4 * (x - x4)^3 / 6 + heaviside(x - x5) * R5 * (x - x5)^3 / 6 
  #  + heaviside(x - x6_p) * P * (x - x6_p)^3 / 6 
  -heaviside(x - a) * (q_a * (x - a)^4 / 24 + r * (x - a)^5 / 120) + 
   heaviside(x - b) * (q_b * (x - b)^4 / 24 + r * (x - b)^5 / 120))

print('w = ',w,'\n\n')

#заменяем в производной дельту на 0
zero(x) = 0


#W'=teta
teta_vspom = diff(w, x)
teta = teta_vspom .substitute_function(dirac_delta, zero)
#print('teta = ',teta,'\n\n')
#print('teta.subs(x = 25) = ',teta.subs(x = 25),'\n\n')

#W''=M1/E*J
M1_vspom =E*J* diff(teta, x)
M1 = M1_vspom.substitute_function(dirac_delta, zero)
#print('M1 = ',M1,'\n\n')
#print('M1.subs(x = 25) = ',M1.subs(x = 25),'\n\n')

#M'=Q
Q_vspom = diff(M1, x)
Q = Q_vspom.substitute_function(dirac_delta, zero) 
#print('Q = ',Q,'\n\n')
#print('Q.subs(x = 25) = ',Q.subs(x = 25),'\n\n')

#подставляю числа из файла
x1=x1.subs(x1=x1_)
print('x1 = ',x1,'\n\n')
x2_k=x2_k.subs(x2_k=x2_k_)
x3=x3.subs(x3=x3_)
x4=x4.subs(x4=x4_)
x5=x5.subs(x5=x5_)
x6_p=x6_p.subs(x6_p=x6_p_)
a=a.subs(a=a_)
b=b.subs(b=b_)
E=E.subs(E=E_)
J=J.subs(J=J_)
M=M.subs(M=M_)
k=k.subs(k=k_)
P=P.subs(P=P_)
q_a=q_a.subs(q_a=q_a_)
q_b=q_b.subs(q_b=q_b_)
w=w.subs(x1=x1_,x2_k=x2_k_,x3=x3_,x4=x4_,x5=x5_,x6_p=x6_p_,a=a_,b=b_,E=E_,J=J_,M=M_,k=k_,q_a=q_a_,q_b=q_b_)
Q=Q.subs(x1=x1_,x2_k=x2_k_,x3=x3_,x4=x4_,x5=x5_,x6_p=x6_p_,a=a_,b=b_,E=E_,J=J_,M=M_,k=k_,q_a=q_a_,q_b=q_b_)
M1=M1.subs(x1=x1_,x2_k=x2_k_,x3=x3_,x4=x4_,x5=x5_,x6_p=x6_p_,a=a_,b=b_,E=E_,J=J_,M=M_,k=k_,q_a=q_a_,q_b=q_b_)
teta=teta.subs(x1=x1_,x2_k=x2_k_,x3=x3_,x4=x4_,x5=x5_,x6_p=x6_p_,a=a_,b=b_,E=E_,J=J_,M=M_,k=k_,q_a=q_a_,q_b=q_b_)


#список для гр условий
		
#Гр условие на правом краю, где приложена сила P		
eq2 = Q.subs(x = x6_p)==P,
eq3 = M1.subs(x = x6_p) == 0,
		
#Гр условия для опор
eq4 = w.subs(x = x1) == 0,
eq5 = k * w.subs(x = x2_k) == R2_k,
eq6 = w.subs(x = x3) == 0,
eq7 = w.subs(x = x4) == 0,
eq8 = w.subs(x = x5) == 0,
	

sol = solve([eq2, eq3, eq4,eq5, eq6, eq7, eq8], [w0, teta0, R1, R2_k, R3, R4, R5], solution_dict=True)

#print(sol)




w0=float(sol[0][w0])
teta0=float(sol[0][teta0])
R1=float(sol[0][R1])
R2_k=float(sol[0][R2_k])
R3=float(sol[0][R3])
R4=float(sol[0][R4])
R5=float(sol[0][R5])

#print('w0 = ',w0,'\n\n')
#print('teta0= ',teta0,'\n\n')
#print('R1= ',R1,'\n\n')
#print('R2_k= ',R2_k,'\n\n')
#print('R3= ',R3,'\n\n')
#print('R4= ',R4,'\n\n')
#print('R5= ',R5,'\n\n')

    
#подставляем константы в w,teta, Q, M1, пишем функции от x чтобы потом преобразовать в массив способом ниже
w2(x) = w.subs(w0 = w0, teta0 = teta0, R1 = R1, R2_k = R2_k, R3 = R3, R4 = R4, R5 = R5)
teta2(x) = teta.subs(w0 = w0, teta0 = teta0, R1 = R1, R2_k = R2_k, R3 = R3, R4 = R4, R5 = R5)
M12(x) = M1.subs(w0 = w0, teta0 = teta0, R1 = R1, R2_k = R2_k, R3 = R3, R4 = R4, R5 = R5)
Q2(x) = Q.subs(w0 = w0, teta0 = teta0, R1 = R1, R2_k = R2_k, R3 = R3, R4 = R4, R5 = R5)
#print('Q2(x=25)= ',Q2(x=25),'\n\n')
#print('Q2= ',Q2,'\n\n')
#print('Q2 = ',Q2,'\n\n')

# переход к масс 
#задаём массив с началом в 0 концос 25 и кол-во знач 1000
x_res = np.linspace(0.0, 25.0, 1000)
w_res = [w2(x2) for x2 in x_res]
Q_res = [Q2(x2) for x2 in x_res]
M_res = [M12(x2) for x2 in x_res]   
teta_res = [teta2(x2) for x2 in x_res]
    

with open('file1.txt', 'w') as file:
    for i in range(len(x_res)):
        file.write(str(x_res[i]) + '\n')
file.close()

with open('file2.txt', 'w') as file:
    for i in range(len(Q_res)):
        file.write(str(Q_res[i]) + '\n')
file.close()

with open('file3.txt', 'w') as file:
    for i in range(len(M_res)):
        file.write(str(M_res[i]) + '\n')
file.close()

with open('file4.txt', 'w') as file:
    for i in range(len(teta_res)):
        file.write(str(teta_res[i]) + '\n')
file.close()

with open('file5.txt', 'w') as file:
    for i in range(len(w_res)):
        file.write(str(w_res[i]) + '\n')
file.close()


try:
	subprocess.run(["g++", "main_si.cpp", "-o", "myprogram"], check=True)
	print("C++ код скомпилирован успешно")
	subprocess.run(["./myprogram"], check=True) 
except subprocess.CalledProcessError as e:
	print(f"Ошибка компиляции: {e}")

	

































    