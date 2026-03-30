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
#include <algorithm>
using namespace std;


class lab2R{
public:    
    class task1 {
        private:
            //================================
            //======== Интерфейсы ============
            //================================
            class ILoggable {
            public:
                virtual void print() = 0;
                virtual void logToFile(string filename) = 0;
                virtual ~ILoggable() {}
            };
            
            class IShuffle {
            public:
                virtual void shuffle() = 0;
                virtual void shuffle(int i, int j) = 0;
                virtual ~IShuffle() {}
            };
            
            //===============================
            //== Базовый абстрактный класс == 
            //===============================
            class mainAbstrClass : public ILoggable {
            protected:
                double* operands;
                int size;
                
            public:
                mainAbstrClass() {
                    size = 20;
                    operands = new double[size];
                    for (int i = 0; i < size; i++) operands[i] = 0;
                }
                
                mainAbstrClass(int n) {
                    size = n;
                    operands = new double[size];
                    for (int i = 0; i < size; i++) operands[i] = 0;
                }
                
                virtual ~mainAbstrClass() {
                    delete[] operands;
                }
                
                void setOperand(int pos, double val) {
                    if (pos >= 0 && pos < size) {
                        operands[pos] = val;
                    }
                }
                
                void setOperands(double ops[], int n) {
                    int lim = (n < size) ? n : size;
                    for (int i = 0; i < lim; i++) {
                        operands[i] = ops[i];
                    }
                }
                
                virtual double calculate() = 0;
                
                void print() override {
                    cout << getSpString() << " = " << calculate() << endl;
                }
                
                void logToFile(string filename) override {
                    ofstream file(filename, ios::app);
                    if (file.is_open()) {
                        file << getSpString() << " = " << calculate() << endl;
                        file.close();
                    }
                }
                
            protected:
                virtual string getSpString() {
                    string result = "";
                    for (int i = 0; i < size; i++) {
                        if (operands[i] < 0) {
                            result += "(" + to_string(operands[i]) + ")";
                        } else {
                            result += to_string(operands[i]);
                        }
                        if (i < size - 1) {
                            result += getOperator();
                        }
                    }
                    return result;
                }
                
                virtual string getOperator() {
                    return " + ";
                }
            };
            
            //===============================
            //========== Наследники =========
            //===============================
            class Summator : public mainAbstrClass {
            public:
                Summator(int n) : mainAbstrClass(n) {}
                
                double calculate() override {
                    double sum = 0;
                    for (int i = 0; i < size; i++) {
                        sum += operands[i];
                    }
                    return sum;
                }
                
            protected:
                string getOperator() override {
                    return " + ";
                }
            };
            
            class Multiplier : public mainAbstrClass {
            public:
                Multiplier(int n) : mainAbstrClass(n) {}
                
                double calculate() override {
                    double product = 1;
                    for (int i = 0; i < size; i++) {
                        product *= operands[i];
                    }
                    return product;
                }
                
            protected:
                string getOperator() override {
                    return " * ";
                }
            };
            
            class Subtractor : public mainAbstrClass {
            public:
                Subtractor(int n) : mainAbstrClass(n) {}
                
                double calculate() override {
                    double result = operands[0];
                    for (int i = 1; i < size; i++) {
                        result -= operands[i];
                    }
                    return result;
                }
                
            protected:
                string getOperator() override {
                    return " - ";
                }
            };
            
            class Divisor : public mainAbstrClass {
            public:
                Divisor(int n) : mainAbstrClass(n) {}
                
                double calculate() override {
                    double result = operands[0];
                    for (int i = 1; i < size; i++) {
                        if (operands[i] == 0) return 0;
                        result /= operands[i];
                    }
                    return result;
                }
                
            protected:
                string getOperator() override {
                    return " / ";
                }
            };
            
            class CustommainAbstrClass : public mainAbstrClass, public IShuffle {
            public:
                CustommainAbstrClass(int n) : mainAbstrClass(n) {}
                
                double calculate() override {
                    double result = operands[0];
                    int sign = -1;
                    for (int i = 1; i < size; i++) {
                        double term = operands[i] / (i + 1);
                        if (sign == -1) {
                            result -= term;
                            sign = 1;
                        } else {
                            result += term;
                            sign = -1;
                        }
                    }
                    return result;
                }
                
                string getSpString() override {
                    string result = "";
                    if (operands[0] < 0) {
                        result += "(" + to_string(operands[0]) + ")";
                    } else {
                        result += to_string(operands[0]);
                    }
                    
                    int sign = -1;
                    for (int i = 1; i < size; i++) {
                        if (sign == -1) {
                            result += " - ";
                        } else {
                            result += " + ";
                        }
                        
                        if (operands[i] < 0) {
                            result += "(" + to_string(operands[i]) + ")";
                        } else {
                            result += to_string(operands[i]);
                        }
                        result += "/" + to_string(i + 1);
                        sign = -sign;
                    }
                    return result;
                }
                
                void shuffle() override {
                    vector<double> negatives;
                    for (int i = 0; i < size; i++) {
                        if (operands[i] < 0) {
                            negatives.push_back(operands[i]);
                        }
                    }
                    sort(negatives.begin(), negatives.end(), greater<double>());
                    int negIndex = 0;
                    for (int i = 0; i < size; i++) {
                        if (operands[i] < 0) {
                            operands[i] = negatives[negIndex++];
                        }
                    }
                }
                
                void shuffle(int i, int j) override {
                    if (i < 0) i = 0;
                    if (j >= size) j = size - 1;
                    if (i >= j) return;
                    
                    vector<double> segment;
                    for (int a = i; a <= j; a++) {
                        segment.push_back(operands[a]);
                    }
                    sort(segment.begin(), segment.end(), greater<double>());
                    for (int a = i; a <= j; a++) {
                        operands[a] = segment[a - i];
                    }
                }
            };
            
        public:
            void demo() {
                srand(time(NULL));
                
                mainAbstrClass* evaluators[3];
                
                Summator* sum = new Summator(2);
                sum->setOperand(0, 39.1);
                sum->setOperand(1, -12.7);
                evaluators[0] = sum;
                
                Multiplier* mult = new Multiplier(4);
                double multVals[] = {-4.5, 2, 3, -10};
                mult->setOperands(multVals, 4);
                evaluators[1] = mult;
                
                CustommainAbstrClass* custom = new CustommainAbstrClass(6);
                double customVals[] = {5, 16, -3, 10, 12};
                custom->setOperands(customVals, 5);
                evaluators[2] = custom;
                
                cout << "\n========== ПЕРВЫЙ ПРОХОД ==========\n" << endl;
                for (int i = 0; i < 3; i++) {
                    evaluators[i]->print();
                    evaluators[i]->logToFile("log.txt");
                }
                
                cout << "\n========== ВТОРОЙ ПРОХОД (перемешивание) ==========\n" << endl;
                for (int i = 0; i < 3; i++) {
                    IShuffle* shuff = dynamic_cast<IShuffle*>(evaluators[i]);
                    if (shuff) {
                        cout << "Объект " << i + 1 << " поддерживает IShuffle" << endl;
                        cout << "До: ";
                        evaluators[i]->print();
                        shuff->shuffle();
                        cout << "После shuffle(): ";
                        evaluators[i]->print();
                        cout << endl;
                    } else {
                        cout << "Объект " << i + 1 << " НЕ поддерживает IShuffle\n" << endl;
                    }
                }
                
                for (int i = 0; i < 3; i++) {
                    delete evaluators[i];
                }
            }
        };
    class task2 {
    public:
        class IPrintable {
        public:
            virtual void printInfo() = 0;
            virtual ~IPrintable() {}
        };

        class Stadium : public IPrintable {
        protected:
            string address;
            string footballClub;
            int sectors;
            int capacity;
            vector<int> matches;

        public:
            Stadium() : sectors(0), capacity(0) {}
            Stadium(string addr, string club, int sec, int cap) {
                address = addr;
                footballClub = club;
                sectors = sec;
                capacity = cap;
            }

            virtual ~Stadium() {}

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

            virtual void printInfo() override {
                cout << "Stadium: " << footballClub << endl;
                cout << "Address: " << address << endl;
                cout << "Capacity: " << capacity << endl;
            }
        };

        class OpenStadium : public Stadium {
        private:
            bool hasRoof;
        public:
            OpenStadium(string addr, string club, int sec, int cap, bool roof)
                : Stadium(addr, club, sec, cap), hasRoof(roof) {}

            void printInfo() override {
                cout << "[Open Stadium]" << endl;
                Stadium::printInfo();
                cout << "Roof: " << (hasRoof ? "Yes" : "No") << endl;
            }
        };

        class IndoorStadium : public Stadium {
        private:
            bool climateControl;
        public:
            IndoorStadium(string addr, string club, int sec, int cap, bool climate)
                : Stadium(addr, club, sec, cap), climateControl(climate) {}

            void printInfo() override {
                cout << "[Indoor Stadium]" << endl;
                Stadium::printInfo();
                cout << "Climate Control: " << (climateControl ? "Yes" : "No") << endl;
            }
        };

        static void run() {
            vector<IPrintable*> objects;

            Stadium* s1 = new Stadium("Address1", "Club1", 10, 50000);
            OpenStadium* s2 = new OpenStadium("Address2", "Club2", 8, 30000, false);
            IndoorStadium* s3 = new IndoorStadium("Address3", "Club3", 12, 40000, true);

            objects.push_back(s1);
            objects.push_back(s2);
            objects.push_back(s3);

            for (auto obj : objects) {
                obj->printInfo();
                cout << endl;
            }

            for (auto obj : objects) {
                if (dynamic_cast<IndoorStadium*>(obj)) {
                    cout << "IndoorStadium" << endl;
                } else if (dynamic_cast<OpenStadium*>(obj)) {
                    cout << "OpenStadium" << endl;
                } else if (dynamic_cast<Stadium*>(obj)) {
                    cout << "Stadium" << endl;
                }
            }

            for (auto obj : objects) delete obj;
        }
    };
};

class labinit {
private:
    lab2R lab;  
public:
    void lab3num1() {
        cout << "\n=== Задание №1===\n";
        lab2R::task1 task1;  
        task1.demo();      
    }

    void lab3num2() {
        cout << "\n=== Задание №2===\n";
        lab2R::task2::run();  
    }
};

int main() {
    labinit labs;
    cout << "Лабораторные работы по ООП. Срез 3-4 лабораторные" << endl 
         << "Сделана:\n студентом гр ИСТ-2А \n Чулков Артем" << endl;
    
    while(true) {
        int num;
        cout << "\nВведите номер лабораторной (3-4): ";
        cin >> num;
        
        switch(num) {
            case 3: {
                int tas;
                cout << "Лабораторная работа №3, выберите задание (1-2): ";
                cin >> tas;
                switch(tas) {
                     case 1: labs.lab3num1(); break;
                     case 2: labs.lab3num2(); break;
                }
                // break;
            }
            case 4: {
                int tas;
                //cout << "Лабораторная работа №4, выберите задание (1-3): ";
                //cin >> tas;
                // switch(tas) {
                //     case 1: labs.lab2num1(); break;
                //     case 2: labs.lab2num2(); break;
                //     case 3: labs.lab2num3(); break;
                //     default: cout << "Нет такого задания\n";
                // }
                cout << "отдел в разработке";

                break;
            }
            default:
                cout << "Неправильный номер, попробуйте снова\n";
        }
    }
    return 0;
}