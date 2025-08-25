#include <fstream> 
#include <iostream>
#include <time.h>
#include <iomanip>//дл€ вывода красивого в файлики
#include <string>//чтобы заработало getline
#include <sstream>//дл€ ss1,ss2,...
#include <cmath>
#include <algorithm>//дл€ sort

using namespace std;

double* peresch_A_loc( double L, double A_K[4][4],double A_res[4][4]) {//пересчЄт локальной матрицы дл€ определенного элемента
	A_res[0][0] = A_K[0][0]/pow(L,3);
	A_res[0][1] = A_res[1][0] = A_K[0][1]/pow(L,2);
	A_res[0][2] = A_res[2][0] = A_K[0][2]/pow(L,3);
	A_res[0][3] = A_res[3][0] = A_K[0][3]/ pow(L, 2);

	A_res[1][1] = A_K[1][1]/L;
	A_res[1][2] = A_res[2][1] = A_K[1][2]/ pow(L, 2);
	A_res[1][3] = A_res[3][1] = A_K[1][3] / L;
	
	A_res[2][2] = A_K[2][2]/pow(L,3);
	A_res[2][3] = A_res[3][2] = A_K[2][3]/ pow(L, 2);

	A_res[3][3] = A_K[3][3]/L;
	return&A_res[0][0];
}

int find_index(double x, double arr[], int size, double eps ) {
	for (int i = 0; i < size; i++) {
		if (fabs(arr[i] - x) < eps) {
			return i;
		}
	}
	return -1;//значение не найдено
}

int main() {
	

	//////////////////////////////////////////////////чтение с файла////////
	
	string line;
	ifstream file("dannye.txt");
	//ifstream file("C:/Users/peshe/AppData/Local/SageMath 9.3/dannye.txt");
	double E, J, M, k, q_a, q_b, P;

	getline(file, line);
	stringstream ss1(line);
	ss1 >> E;

	getline(file, line);
	stringstream ss2(line);
	ss2 >> J;

	getline(file, line);
	stringstream ss3(line);
	ss3 >> M;

	getline(file, line);
	stringstream ss4(line);
	ss4 >> k;

	getline(file, line);
	stringstream ss5(line);
	ss5 >> q_a;

	getline(file, line);
	stringstream ss6(line);
	ss6>> q_b;

	getline(file, line);
	stringstream ss7(line);
	ss7 >> P;

	string line_pust;
	getline(file, line_pust);

	double x1, x2_k, x3, x4, x5, x6_p, a, b;

	getline(file, line);
	stringstream ss8(line);
	ss8 >> x1;

	getline(file, line);
	stringstream ss9(line);
	ss9 >> x2_k;

	getline(file, line);
	stringstream ss10(line);
	ss10 >> x3;

	getline(file, line);
	stringstream ss11(line);
	ss11 >> x4;

	getline(file, line);
	stringstream ss12(line);
	ss12 >> x5;

	getline(file, line);
	stringstream ss13(line);
	ss13 >> x6_p;

	getline(file, line);
	stringstream ss14(line);
	ss14 >> a;

	getline(file, line);
	stringstream ss15(line);
	ss15 >> b;

	file.close();
	////////////////////////////////////////////////////////////////////////////////
	const int m = 4; 

	//double setka[] = { 0., 1.,2., x1 ,4.,5., x2_k,8.,a,x3,11.,14.,x4,16.,18., x5,20.,b,22.,23.,24., x6_p };
	double setka[] = { 0., 1.,2., x1 ,4.,5., x2_k,7.,8.,a,x3,11.,12.,13.,14.,x4,16.,17.,18., x5,20.,b,22.,23.,24., x6_p };
	//double setka[] = { 0., x1 ,x2_k,a,x3 ,x4,x5,b,x6_p };
	//double setka[] = { 0., x1 ,x2_k,a,x3,12.,13.,14.,x4,x5,b,22.,23.,24.,x6_p };
	
	int uzl = sizeof(setka)/sizeof(setka[0]);//число узлов в сетке
	sort(setka,setka+uzl);
	for (int i = 0; i < uzl; i++) {
		cout << setka[i] << ' ';
	}
	cout<<endl;
	int Ke = uzl - 1;//число конечных элементов
	cout << uzl<<endl;
	cout << Ke << endl;
	
	////////ищу индекс узла
	double epsilon = 1e-6;
	int ind_R1 = find_index(x1, setka, uzl, epsilon);
	int ind_R2k= find_index(x2_k, setka, uzl, epsilon);
	int ind_R3=find_index(x3, setka, uzl, epsilon);
	int ind_R4 = find_index(x4, setka, uzl, epsilon);
	int ind_R5 = find_index(x5, setka, uzl, epsilon);
	int ind_a = find_index(a, setka, uzl, epsilon);
	int ind_b = find_index(b, setka, uzl, epsilon);
	int ind_P = find_index(x6_p, setka, uzl, epsilon);

	//cout << '!' << endl;
	//cout << ind_R1 << ' ' << ind_R2k << ' ' << ind_R3 << ' ' << ind_R4 << ' ' << ind_R5 << ' ' << ind_a << ' ' << ind_b << ' ' << ind_P << endl;
	//cout << '!' << endl;

	int nom_uzl_op[4] = { ind_R1,ind_R3,ind_R4,ind_R5 };



	double* dlina= new double[Ke];
	
	for (int i = 0; i < Ke; i++) {
		dlina[i] = setka[i + 1] - setka[i];
	}
	/*for (int i = 0; i < Ke; i++) { //вывод длин  Ё
		cout << dlina[i] << ' ';
	}
	cout << endl;*/

	double A_K[m][m];//локальна€ матрица жЄсткости
	double A_res[m][m];


	A_K[0][0] = 12 * E * J;
	A_K[0][1] = A_K[1][0]= 6 * E * J;
	A_K[2][0] = A_K[0][2] = -12 * E * J;
	A_K[0][3]= A_K[3][0] = 6  * E * J;
	A_K[1][1] = 4 *  E * J;
	A_K[1][2]= A_K[2][1] = -6 * E * J;
	A_K[1][3]= A_K[3][1] = 2  * E * J;
	A_K[2][2] = 12 * E * J;
	A_K[2][3] = A_K[3][2] = -6 * E * J;
	A_K[3][3] = 4 * E * J;

	double** A_Glob=new double* [2*uzl];
	for (int i = 0; i < 2*uzl; i++) {
		A_Glob[i] = new double[2*uzl];
		for (int j = 0; j < 2*uzl; j++) {
			A_Glob[i][j] = 0;
		}
	}

	/*for (int i = 0; i < 4; i++) { //вывод локальной матрицы жЄсткости
		for (int j = 0; j < 4; j++) {
			cout << A_K[i][j] << ' ';
		}
		cout << endl;
	}
	for (int i = 0; i < L; i++) {
		for (int j = 0; j < L; j++) {
			cout << A_Glob[i][j] << ' ';
		}
		cout << endl;
	}*/

	// формирование глобальной матрицы жесткости
	for (int i = 0; i < Ke; i++) {
		double coeff = dlina[i]; // длина текущего элемента
		peresch_A_loc(coeff, A_K, A_res); //пересчЄт матрицы с учЄтом L
		for( int s=0; s<m;  s++){
			for (int j = 0; j < m; j++) {
			A_Glob[2*i + s][2*i + j] += A_res[s][j]; 
			}
		}
	}

	/*for (int i = 0; i < 2*uzl; i++) {
		for (int j = 0; j < 2*uzl; j++) {
			cout << A_Glob[i][j] << ' ';
		}
		cout << endl;
	}*/

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	double* R = new double[2*uzl];
	for (int i = 0; i < 2*uzl; i++) {
		R[i] = 0.0;
	}

	///учЄт распр нагр////
	double betta = (q_b - q_a) / (b - a);//угол наклона нагрузки
	double q1 = q_a;//q1
	//cout << ind_b - ind_a << endl;
	double q2 = q_a;
	for (int i = ind_a; i < ind_b; i++) {//идЄм по элементам и заполн€ем дл€ каждого правую часть(соответствуют 4 шт одному кэ) 
		q2 += dlina[i] * betta;//q2
		R[2 * i + 0] -= 3. * q2* dlina[i] / 20. + 7. * q1 * dlina[i] / 20.;
		R[2 * i + 1] -= q2 * dlina[i]/ 30. + q1 * dlina[i] / 20.;
		R[2 * i + 2] -= 7 * q2 * dlina[i] / 20. + 3. * q1 *dlina[i] / 20.;
		R[2 * i + 3] += (q2 * dlina[i] / 20. + q1 * dlina[i] / 30.);
		q1 += dlina[i] * betta;
		
	}

	
	//////учЄт силы P////////
	R[ind_P * 2] -= P;
	//////учЄт момента M///////
	R[0 * 2+1] -= M;


	/////учЄт опор////////
	for (int i = 0; i < 4; i++) {//число опор у мен€ 4
		for (int j = 0; j < 2*uzl; j++) {//идЄм по сторчкам или столбцам матрицы
			A_Glob[2 * nom_uzl_op[i]][j] = 0.;//занул€ю столбец матрицы дл€ каждой опоры
			A_Glob[j][2 * nom_uzl_op[i]] = 0.;//занул€ю строчку матрицы дл€ каждой опоры
		}

	A_Glob[2 * nom_uzl_op[i]][2 * nom_uzl_op[i]] = 1.;
	R[2*nom_uzl_op[i]] = 0.;
	}

	/*cout << endl;
	for (int i = 0; i < 2*uzl; i++) {
		for (int j = 0; j < 2*uzl; j++) {
			cout << A_Glob[i][j] << ' ';
		}
		cout << endl;
	}*/

	//////учЄт пружины//////
	A_Glob[2 * ind_R2k][2 * ind_R2k] += k;


	/*cout << '!' << endl;
	for (int i = 0; i < 2*uzl; i++) {
		cout << R[i] << ' '  ;
	}
	cout << '!' << endl;*/



	
	
	////////////////////////////////////метод сопр€жЄнных градиентов////////////////////////////////

		//всЄ что с pred относитс€ к "к", без него- "к+1"
	double* x_G=new double[2*uzl];//на к+1 и есть решение
	double* x_pred_G=new double[2*uzl];//приближение на к
	double* p_pred = new double[2*uzl];//pk вектр направлени€
	double* r_pred = new double[2*uzl];// нев€зка на k
	double* r = new double[2*uzl];//нова€ нев€зка на к+1
	double alfa = 0.0;
	double betta1 = 0.0;
	double* A_mult_p = new double[2*uzl];//произведение матрицы A на вектор p A*pk

	for (int i = 0; i < 2*uzl; i++) {
		x_G[i] = 0.0;
		x_pred_G[i] = 0.0;//начальное приближение - 0
		r[i] = 0.0;
		p_pred[i] = 0.0;
		r_pred[i] = 0.0;
	}


	for (int i = 0; i < 2*uzl; i++) {
		r_pred[i] = R[i];//r0=B-Ax0=B-0
		p_pred[i] = r_pred[i];//po=r0
	}

	double delta = 1.0;//чтобы зайти в в вайл
	int iter = 0; //число итераций
	double e = 1e-6;

	double norm = 0.0;
	for (int i = 0; i < 2*uzl; i++) {
		if (abs(r_pred[i]) > norm) {
			norm = abs(r_pred[i]);
		}
	}
	while ((norm > e) && (iter < 1000)) {
		double mult_vect = 0.0;//проиведение дл€ подсчЄта знаменател€ альфа
		double mult_r_r_pred = 0.0;//проиведение дл€ подсчЄта числител€ альфа
		double mult_r_r = 0.0;// произведени€ дл€ подчЄта числител€ бетта
		delta = 0.0;

		for (int i = 0; i < 2*uzl; i++) {
			A_mult_p[i] = 0;
		}

		//считаем произведение матрицы на вектор A*pк 
		for (int i = 0; i < 2*uzl; i++) {
			for (int j = 0; j < 2*uzl; j++) {
				A_mult_p[i] += A_Glob[i][j] * p_pred[j];
			}
		}

		for (int i = 0; i < 2*uzl; i++) {
			mult_vect += p_pred[i] * A_mult_p[i];//pk*(Apк)
			mult_r_r_pred += r_pred[i] * r_pred[i];//rk*rk
		}


		alfa = mult_r_r_pred / mult_vect;

		for (int i = 0; i < 2*uzl; i++) {
			x_G[i] = x_pred_G[i] + alfa * p_pred[i];//новое приближение
			r[i] = r_pred[i] - alfa * A_mult_p[i];//нова€ нев€зка

		}

		for (int i = 0; i < 2*uzl; i++) {
			mult_r_r += r[i] * r[i];//произведение дл€ подчЄта бетты в числителе r(k+1)*r(k+1)
		}

		betta1 = mult_r_r / mult_r_r_pred;

		for (int i = 0; i < 2*uzl; i++) {//новый вектор направления
			p_pred[i] = r[i] + betta1 * p_pred[i];
		}

		norm = 0.0;
		for (int i = 0; i < 2*uzl; i++) {
			if (abs(r[i]) > norm) {
				norm = abs(r[i]);
			}
		}

		for (int i = 0; i < 2*uzl; i++) {
			x_pred_G[i] = x_G[i];//x(k)=x(k+1)
			r_pred[i] = r[i];//r(к)=r(к+1)
		}
		iter++;
	}
	
	

	cout << endl;
	/*cout << "reshenie sopr" << endl;
	for (int i = 0; i < 2*uzl; i++) {
		cout << x_G[i] << " ";
	}*/

	/////////////////////////////////////////////////////////////////////////////////////////////////////
	ofstream xf("x.txt");
	ofstream Qf("Q.txt");
	ofstream Mf("M.txt");
	ofstream W("W.txt");
	ofstream Teta("Teta.txt");

	
	double  kof=0.;
	int Kol_x = 1000; // количество точек на конечном элементе 
	for (int i = 0; i < Ke; i++){  
		for (int j = 0; j < Kol_x; j++){
			double x = j / 1000. * dlina[i];
			
			xf << (kof + x) << endl;

			W << (x_G[2 * i + 0] * (1. - 3. * pow(x, 2) / pow(dlina[i], 2) + 2. * pow(x, 3) / pow(dlina[i], 3))
				+ x_G[2 * i + 1] * (x - 2. * pow(x, 2) / dlina[i] + pow(x, 3) / pow(dlina[i], 2))
				+ x_G[2 * i + 2] * (3. * pow(x, 2) / pow(dlina[i], 2) - 2. * pow(x, 3) / pow(dlina[i], 3))
				+ x_G[2 * i + 3] * (-pow(x, 2) / dlina[i] + pow(x, 3) / pow(dlina[i], 2))) << endl;

			Teta << (x_G[2 * i + 0] * (-6. * x / pow(dlina[i], 2) + 6. * pow(x, 2) / pow(dlina[i], 3))
				+ x_G[2 * i + 1] * (1. - 4. * x / dlina[i] + 3. * pow(x, 2) / pow(dlina[i], 2))
				+ x_G[2 * i + 2] * (6. * x / pow(dlina[i], 2) - 6. * pow(x, 2) / pow(dlina[i], 3))
				+ x_G[2 * i + 3] * (-2. * x / dlina[i] + 3. * pow(x, 2) / pow(dlina[i], 2))) << endl;

			Mf << E * J * (x_G[2 * i + 0] * (-6. / pow(dlina[i], 2) + 12. * x / pow(dlina[i], 3)) +
				x_G[2 * i + 1] * (-4. / dlina[i] + 6. * x / pow(dlina[i], 2)) +
				x_G[2 * i + 2] * (6. / pow(dlina[i], 2) - 12. * x / pow(dlina[i], 3)) +
				x_G[2 * i + 3] * (-2. / dlina[i] + 6. * x / pow(dlina[i], 2))) << endl;

			Qf << E*J*(x_G[2 * i + 0] * 12. / pow(dlina[i], 3) 
				+ x_G[2 * i + 1] * 6./ pow(dlina[i], 2)
				- x_G[2 * i + 2] * 12. / pow(dlina[i], 3)
				+ x_G[2 * i + 3] * 6. / pow(dlina[i], 2)) << endl;
		}

		kof += dlina[i];
		//cout << kof << endl;
	}

	xf.close();
	Qf.close();
	Mf.close();
	W.close();
	Teta.close();

	system("python PythonApplication1.py");
	
	

	delete[] dlina;
	delete[] R;
	delete[] x_pred_G;
	delete[] p_pred;
	delete[] r_pred;
	delete[] r;
	delete[] x_G;
	delete[] A_mult_p;
	for (int i = 0; i < 2*uzl; i++) {
		delete[] A_Glob[i];
	}
	delete[] A_Glob;

	return 0;

}
