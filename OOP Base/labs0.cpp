#include <cstdio>
#include <string>
#include <iostream>
#include <vector>
#include <array>
#include <random>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <fstream>
using namespace std;

//consts for labs

//Lab0 task1 
int N = 15;






class lab0R{



public:
	
	double task1(double in[], double out[], int size) {
	    
	    for (int i = 0; i < size; i++) {
	        double r = (double)rand() / RAND_MAX;
	        in[i] = 20.0 + r * (100.0 - 20.0);
	    }


	    double original[N];
	    for (int i = 0; i < size; i++) {
	        original[i] = in[i];
	    }


	    double minValue = in[0];
	    int minIndex = 0;
	    for (int i = 1; i < size; i++) {
	        if (in[i] < minValue) {
	            minValue = in[i];
	            minIndex = i;
	        }
	    }
	    for (int i = 0; i < size; i++) {
	        in[i] = in[i] - minValue;
	    }
	    for (int i = 0; i < size; i++) {
	        if (i <= minIndex)
	            out[i] = original[i];
	        else
	            out[i] = minValue;
	    }
	    return minValue;
	}
	class Task2{
	private:
		int factorial(int num){
			int result = 1;
			for(int i = 1; i <= num; i++) {result = result*i;}
			return result;

		}
	public:
		int** init2D(int rows, int cols) {
		    int** arr = new int*[rows];
		    for (int i = 0; i < rows; i++) {
		        arr[i] = new int[cols];
		        for (int j = 0; j < cols; j++) {
		            *(*(arr + i) + j) = factorial(i) + factorial(j); 
		        }
		    }
		    return arr;
		}

		void print2D(int** arr, int rows, int cols) {
		    for (int i = 0; i < rows; i++) {
		        for (int j = 0; j < cols; j++)
		            cout << setw(8) << *(*(arr + i) + j);
		        cout << endl;
		    }
		}

		int* convert2DTo1D(int** arr, int rows, int cols) {
		    int* result = new int[15]; 
		    int k = 0;
		    for (int i = 0; i < rows; i++) {
		        if (i % 2 == 0) { 
		            for (int j = 0; j < cols; j++) {
		                *(result + k) = *(*(arr + i) + j);
		                k++;
		            }
		        }
		    }
		    return result;
		}

		void print1D(int* arr, int size) {
		    for (int i = 0; i < size; i++)
		        cout << setw(8) << *(arr + i);
		    cout << endl;
		}

		void delete2D(int** arr, int rows) {
		    for (int i = 0; i < rows; i++)
		        delete[] arr[i];
		    delete[] arr;
		}
	};
	char* task3(char* str, int symbol){
	    while(*str){
	        if(*str == symbol){
	            return str;
	        }
	        str++;
	    }
	    return nullptr;   // если не нашли — возвращаем nullptr
	}
};


class lab1R{

public: 
	class Task1{
	private:
		int factorial(int n){
			int result = 1;
			for(int i = 1; i<=n; i++){result*=i;}
			return result;}
	public:
		template <typename T>
		class Vector{
			private:
				T* arr; 
				int arrSize;
			public:
				Vector(int size){ 
					arrSize = size; 
					arr = new T[arrSize]; 
					for (int i = 0; i < arrSize; i++) {arr[i] = 0;} 
				}
				~Vector() {
					delete[] arr;
				} 
				int size() const {
					return arrSize;
				}
				T& operator[](int index) { return arr[index];}

				Vector& operator++(){
					for (int i = 0; i < arrSize; i++){
						arr[i]++ ;
					}
					return *this;
				}
				Vector operator++(int){
					Vector old = *this;
					++(*this);
					return old;
				}
				Vector& operator--(){
					for(int i = 0 ; i<arrSize; i++){
						arr[i]--;

					}
					return *this;
				}
				Vector operator--(int){
					Vector old = *this;
					--(*this);
					return old;
				}

		};
		template <typename T>
		class Matrix{
		private:
			T** matrix;
			int cols;
			int rows;
		public:
			Matrix(int c, int r){
				rows = r;
				cols = c;

				matrix = new T*[rows];
				for(int i = 0; i < rows; i++) {
					matrix[i] = new T[cols];
					for(int j = 0; j < cols; j++){
						matrix[i][j] = 0;
					}

				}
			}
			~Matrix(){
				for(int i = 0; i < rows; i++){
					delete[] matrix[i];
				}
				delete[] matrix;
			}
			T at(int i, int j) const {
				return matrix[i][j];
			}

			void set(int i, int j, T val){
				matrix[i][j] = val;
			}
			int size() const{
				return cols * rows;
			}
			Matrix& operator++(){
				for(int i = 0; i < rows; i++){
					for(int j = 0 ; j < cols; j++){
						matrix[i][j]++;
					}
				}
			return *this;
			}
			Matrix& operator--(){
				for(int i = 0; i < rows; i++){
					for(int j = 0 ; j < cols; j++){
						matrix[i][j]--;
					}
				}
			return *this;
			}
			Matrix operator++(int){
				Matrix old = *this;
				++(*this);
				return old;
			}
			Matrix operator--(int){
				Matrix old = *this;
				--(*this);
				return old;
			}
		
		};
		Task1(){
			int cols = 5;
			int rows = 5;
			Matrix<int> matr(rows,cols);
			for(int i = 0; i < rows; i++){
				for(int j = 0; j < cols;j++){
					matr.set(i,j, factorial(i)+factorial(j));
				}
			}
			cout <<"Matrix: \n";
			for(int i = 0; i < rows; i++ ){
				for(int j = 0; j < cols; j++ ){
					cout << matr.at(i,j) << "\t";
				}
				cout << endl;
			}
			int size = 0;
			for(int i = 0; i < rows; i++){
				for(int j = 0; j < cols; j++){
					if(i % 2 ==0){
						size++;
					}
				}
			}
			Vector<int> vector(size);
			int index = 0;
			for(int i = 0; i < rows; i++ ){
				for(int j = 0; j < cols; j++ ){
					vector[index] = matr.at(i,j);
					index++;
				}
			}
			cout << "\n Result: [";
			for(int i = 0; i < 5; i++ ){
				cout << vector[i] << ", ";
			}
			cout << " ]" << endl;

		}
		
	};
	class Task2 {
	private:
	    int chislitel;
	    int znamenatel;
	    static int count;

	public:
	    Task2(int n = 0, int d = 1) {
	        chislitel = n;
	        znamenatel = (d == 0) ? 1 : d;
	        count++;
	        reduce();
	    }
	    
	    ~Task2() {
	        count--;
	    }
	    
	    void reduce() {
	        int g = gcd(abs(chislitel), abs(znamenatel));
	        chislitel /= g;
	        znamenatel /= g;
	        if (znamenatel < 0) {
	            chislitel = -chislitel;
	            znamenatel = -znamenatel;
	        }
	    }
	    
	    static int gcd(int a, int b) {
	        while (b != 0) {
	            int t = b;
	            b = a % b;
	            a = t;
	        }
	        return a;
	    }
	    
	    Task2 operator+(const Task2& other) {
	        return Task2(
	            chislitel * other.znamenatel + other.chislitel * znamenatel,
	            znamenatel * other.znamenatel
	        );
	    }
	    
	    Task2 operator-(const Task2& other) {
	        return Task2(
	            chislitel * other.znamenatel - other.chislitel * znamenatel,
	            znamenatel * other.znamenatel
	        );
	    }
	    
	    Task2 operator*(const Task2& other) {
	        return Task2(
	            chislitel * other.chislitel,
	            znamenatel * other.znamenatel
	        );
	    }
	    
	    Task2 operator/(const Task2& other) {
	        return Task2(
	            chislitel * other.znamenatel,
	            znamenatel * other.chislitel
	        );
	    }
	    
	    string get() {
	        return to_string(chislitel) + "/" + to_string(znamenatel);
	    }
	    
	    void print() {
	        cout << get();
	    }
	    
	    static int getCount() {
	        return count;
	    }
	    

	    static void printAsFraction(double d) {
	        string s = to_string(d);
	        // убираем лишние нули в конце
	        while (s.length() > 0 && (s.back() == '0' || s.back() == '.')) {
	            if (s.back() == '.') {
	                s.pop_back();
	                break;
	            }
	            s.pop_back();
	        }
	        
	        int pos = s.find('.');
	        if (pos == string::npos) {

	            cout << s << "/1" << endl;
	            return;
	        }
	        
	        int digits = s.length() - pos - 1;
	        string numStr = s.substr(0, pos) + s.substr(pos + 1);
	        long long numerator = stoll(numStr);
	        long long denominator = 1;
	        for (int i = 0; i < digits; i++) denominator *= 10;
	        
	        Task2 f(numerator, denominator);
	        f.print();
	        cout << endl;
	    }
	    
	    static void printAsFraction(const char* dec) {
	        string s(dec);
	        int pos = s.find('.');
	        if (pos == string::npos) {
	            cout << s << "/1" << endl;
	            return;
	        }
	        
	        int digits = s.length() - pos - 1;
	        string numStr = s.substr(0, pos) + s.substr(pos + 1);
	        long long numerator = stoll(numStr);
	        long long denominator = 1;
	        for (int i = 0; i < digits; i++) denominator *= 10;
	        
	        Task2 f(numerator, denominator);
	        f.print();
	        cout << endl;
	    }
	};
	class Task3 {
	private:
	    string address;
	    string footballClub;
	    int sectors;
	    int capacity;
	    vector<int> matches;

	public:
	    Task3() {
	        sectors = 0;
	        capacity = 0;
	    }
	    
	    Task3(string addr, string club, int sec, int cap) {
	        address = addr;
	        footballClub = club;
	        sectors = sec;
	        capacity = cap;
	    }
	    
	    void setAddress(string addr) { address = addr; }
	    void setClub(string club) { footballClub = club; }
	    void setSectors(int sec) { sectors = sec; }
	    void setCapacity(int cap) { capacity = cap; }
	    
	    string getAddress() { return address; }
	    string getClub() { return footballClub; }
	    int getSectors() { return sectors; }
	    int getCapacity() { return capacity; }
	    
	    void playMatch(int spectators) {
	        if (spectators > capacity) spectators = capacity;
	        matches.push_back(spectators);
	    }
	    
	    double getAverageFillPercent() {
	        if (matches.empty() || capacity == 0) return 0;
	        double sum = 0;
	        for (int m : matches) {
	            sum += (double)m / capacity * 100;
	        }
	        return sum / matches.size();
	    }
	    
	    void serialize(string filename) {
	        ofstream file(filename);
	        file << address << endl;
	        file << footballClub << endl;
	        file << sectors << endl;
	        file << capacity << endl;
	        file << matches.size() << endl;
	        for (int m : matches) {
	            file << m << endl;
	        }
	        file.close();
	    }
	    
	    void deserialize(string filename) {
	        ifstream file(filename);
	        if (!file.is_open()) return;
	        getline(file, address);
	        getline(file, footballClub);
	        file >> sectors;
	        file >> capacity;
	        int matchCount;
	        file >> matchCount;
	        matches.clear();
	        for (int i = 0; i < matchCount; i++) {
	            int m;
	            file >> m;
	            matches.push_back(m);
	        }
	        file.close();
	    }
	};

};

int lab1R::Task2::count = 0;
//Примиер ООП
//Полиморфизм
class labInit{
private:    // Инкапсуляция
	lab0R lab1;  // Наследование
public:
	void lab1num1(){
		printf("Лабораторная работа №1 \n 	задание №1 - операции над массивами");
	    srand((unsigned)time(NULL));

	    double in[N] = {0};   
	    double out[N] = {0};

	    double minValue = lab1.task1(in, out, N);  // Наследование\полиморфизм

	    printf("минимальный = %.2f\n\n", minValue);

	    printf("Модифицированный:\n");
	    for (int i = 0; i < N; i++) {
	        printf("%.2f ", in[i]);
	    }

	    printf("\n\nВывод:\n");
	    for (int i = 0; i < N; i++) {
	        printf("%.2f ", out[i]);
	    }

	    printf("\n");
	}
	void lab1num2(){
		int rows = 5, cols = 5;
		lab0R::Task2 lab1task2;


	    int** matrix = lab1task2.init2D(rows, cols);

	    cout << "Исходный 2D массив:\n";
	    lab1task2.print2D(matrix, rows, cols);

	    int* oneD = lab1task2.convert2DTo1D(matrix, rows, cols);

	    cout << "\nРезультат 1D массива:\n";
	    lab1task2.print1D(oneD, 15);

	    delete[] oneD;
	    lab1task2.delete2D(matrix, rows);
	}
	void lab1num3(){
		char text[100];
		char symb;
		cout << "Текст(максимум 100 символов): ";
		cin.getline(text, 99);
		cout << "Символ для поиска: "; cin >> symb;
		const char* result = lab1.task3(text, symb);
		if(result){
			cout << "Итог: " << result <<endl;
		}else {
			cout << "Символа в текста нет";
		}
	}
	void lab2num1() {
        cout << "\n=== Лаба 2, задание 1: Vector/Matrix ===\n";
        lab1R::Task1 task1;
    }
    
    void lab2num2() {
        cout << "\n=== Лаба 2, задание 2: Fraction ===\n";
        lab1R::Task2 a(1, 2);
        lab1R::Task2 b(1, 3);
        
        lab1R::Task2 sum = a + b;
        lab1R::Task2 diff = a - b;
        lab1R::Task2 prod = a * b;
        lab1R::Task2 quot = a / b;
        
        cout << "1/2 + 1/3 = "; sum.print(); cout << endl;
        cout << "1/2 - 1/3 = "; diff.print(); cout << endl;
        cout << "1/2 * 1/3 = "; prod.print(); cout << endl;
        cout << "1/2 / 1/3 = "; quot.print(); cout << endl;
        
        cout << "\nДесятичные дроби:\n";
        lab1R::Task2::printAsFraction(0.25);
        lab1R::Task2::printAsFraction("0.125");
        
        cout << "\nВсего дробей создано: " << lab1R::Task2::getCount() << endl;
    }
    
    void lab2num3() {
        cout << "\n=== Лаба 2, задание 3: Stadium ===\n";
        srand(time(NULL));
        
        lab1R::Task3* s1 = new lab1R::Task3();
        s1->setAddress("Moscow");
        s1->setClub("Spartak");
        s1->setSectors(4);
        s1->setCapacity(45000);
        
        lab1R::Task3* s2 = new lab1R::Task3();
        s2->setAddress("St. Petersburg");
        s2->setClub("Zenit");
        s2->setSectors(5);
        s2->setCapacity(50000);
        
        lab1R::Task3 s3("Moscow", "CSKA", 4, 30000);
        
        lab1R::Task3* stadiums[] = {s1, s2, &s3};
        
        for (int m = 0; m < 4; m++) {
            for (int i = 0; i < 3; i++) {
                int spectators = rand() % (stadiums[i]->getCapacity() + 1);
                stadiums[i]->playMatch(spectators);
            }
        }
        
        for (int i = 0; i < 2; i++) {
            for (int j = i + 1; j < 3; j++) {
                if (stadiums[i]->getAverageFillPercent() < stadiums[j]->getAverageFillPercent()) {
                    lab1R::Task3* temp = stadiums[i];
                    stadiums[i] = stadiums[j];
                    stadiums[j] = temp;
                }
            }
        }
        
        cout << "\nСтадионы по среднему проценту заполнения:\n";
        for (int i = 0; i < 3; i++) {
            cout << stadiums[i]->getClub() << " - " 
                 << stadiums[i]->getAverageFillPercent() << "%" << endl;
        }
        
        delete s1;
        delete s2;
    }
};	

 

int main() {
    labInit labs;
    cout << "Лабораторные работы по ООП. Срез 1-2 лабораторные" << endl 
         << "Сделана:\n студентом гр ИСТ-2А \n Чулков Артем" << endl;
    
    while(true) {
        int num;
        cout << "\nВведите номер лабораторной (1-2): ";
        cin >> num;
        
        switch(num) {
            case 1: {
                int tas;
                cout << "Лабораторная работа №1, выберите задание (1-3): ";
                cin >> tas;
                switch(tas) {
                    case 1: labs.lab1num1(); break;
                    case 2: labs.lab1num2(); break;
                    case 3: labs.lab1num3(); break;
                    default: cout << "Нет такого задания\n";
                }
                break;
            }
            case 2: {
                int tas;
                cout << "Лабораторная работа №2, выберите задание (1-3): ";
                cin >> tas;
                switch(tas) {
                    case 1: labs.lab2num1(); break;
                    case 2: labs.lab2num2(); break;
                    case 3: labs.lab2num3(); break;
                    default: cout << "Нет такого задания\n";
                }
                break;
            }
            default:
                cout << "Неправильный номер, попробуйте снова\n";
        }
    }
    return 0;
}