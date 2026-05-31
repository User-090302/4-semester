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
#include <cctype>
#include <map>

using namespace std;

// #############################################
// ################## TASK I ###################
// #############################################


template <typename T>
class DataT {
private:
    T* data;
    int size;
    int limit = 64;
    int thSize = 0;
public:
    DataT(int s) : size((s < 64) ? s : 64) {
        data = new T[size];
        if (s > limit) cout << "Максимальный размер 64! Установлен размер в 64 элемента";
    }

    ~DataT() {
        delete[] data;
    }

    void overflowBuffer() {
        ofstream file;
        file.open("dump.dat", ios::binary | ios::app);
        file.write(reinterpret_cast<char*>(data), thSize * sizeof(T));
        file.close();
        clear();
    }

    void readFile() {
        ifstream file("dump.dat", ios::binary);
        if (!file.is_open()) return;
        
        file.read(reinterpret_cast<char*>(data), size * sizeof(T));
        thSize = file.gcount() / sizeof(T);
        file.close();
        ofstream outFile("dump.dat", ios::trunc);
        outFile.close();
    }

    void clear() {
        delete[] data;
        data = new T[size];
        thSize = 0;
    }

    T get(int index) {
        return data[index];
    }

    T peek() {
        if (thSize == 0) throw "Empty";
        return data[0];
    }

    T pop() {
        if (thSize == 0) throw "Empty";
        T result = data[0];
        for (int i = 0; i < thSize - 1; i++) {
            data[i] = data[i + 1];
        }
        thSize--;
        if (thSize == 0) {
            readFile();
        }
        return result;
    }

    void push(T d) {
        if (thSize >= limit) {
            overflowBuffer();
        }
        data[thSize++] = d;
    }

    void push(T elems[], int n) {
        for (int i = 0; i < n; i++) {
            if (thSize >= limit) {
                overflowBuffer();
            }
            data[thSize++] = elems[i];
        }
    }
};

template <>
class DataT<char> {
private:
    char* data;
    int size;
    int limit = 64;
    int thSize = 0;
public:
    DataT(int s) : size((s < 64) ? s : 64) {
        data = new char[size];
        if (s > limit) cout << "Максимальный размер 64! Установлен размер в 64 элемента";
    }

    ~DataT() {
        delete[] data;
    }

    void overflowBuffer() {
        ofstream file;
        file.open("dump.dat", ios::binary | ios::app);
        file.write(reinterpret_cast<char*>(data), thSize * sizeof(char));
        file.close();
        clear();
    }

    void readFile() {
        ifstream file("dump.dat", ios::binary);
        if (!file.is_open()) return;
        
        file.read(reinterpret_cast<char*>(data), size * sizeof(char));
        thSize = file.gcount() / sizeof(char);
        file.close();
        
        ofstream outFile("dump.dat", ios::trunc);
        outFile.close();
    }

    void clear() {
        delete[] data;
        data = new char[size];
        thSize = 0;
    }

    char get(int index) {
        return data[index];
    }

    char peek() {
        if (thSize == 0) throw "Empty";
        return data[0];
    }

    char pop() {
        if (thSize == 0) throw "Empty";
        char result = data[0];
        for (int i = 0; i < thSize - 1; i++) {
            data[i] = data[i + 1];
        }
        thSize--;
        if (thSize == 0) {
            readFile();
        }
        return result;
    }

    void push(char d) {

        if (d == '?' || d == '!' || d == '.' || d == ',' || d == '/' || d == '-') {
            d = '_';
        }
        if (thSize >= limit) {
            overflowBuffer();
        }
        data[thSize++] = d;
    }

    void push(char elems[], int n) {
        for (int i = 0; i < n; i++) {
            if (thSize >= limit) {
                overflowBuffer();
            }
            char d = elems[i];
            if (d == '?' || d == '!' || d == '.' || d == ',' || d == '/' || d == '-') {
                d = '_';
            }
            data[thSize++] = d;
        }
    }


    char popUpper() {
        char c = pop();
        return toupper(c);
    }

    char popLower() {
        char c = pop();
        return tolower(c);
    }
};

// #############################################
// ################## TASK II ##################
// #############################################
class task2{
private:
    string buffer;
    map<string,int> buffSplit;
    string filename = "test.txt";
public:
    task2(){
        
        buffer = openfile(filename);
        buffSplit = split();

    }
    string openfile(string filename){
        ifstream file(filename);

        string result, line;
        while(getline(file,line)){
            result+= line + "\n";
        }
        
        file.close();
        
       return result;
    }
    map<string, int> split(){
        vector<string> prom;
        string bufferSp;
        
        for(int i = 0; i < buffer.length(); i++)
        {
            if(buffer[i] == '!' || buffer[i] == ',' || buffer[i] == '.' || buffer[i] == ' ' || buffer[i] == '?' || buffer[i] == '-' || buffer[i] == ':' || buffer[i] == ';'){
                if(bufferSp.length() > 3){
                    prom.push_back(bufferSp);
                }
                bufferSp = "" ;
                }
                else {
                    bufferSp += buffer[i];
                }
            }
        if(bufferSp.length() > 3) prom.push_back(bufferSp);

        map<string, int> result;
        for(auto i:prom){
            result[i]++;
        }
        
        return result;
    }

    
    void print(){

        map<string,int> result;
        
        for(auto i = buffSplit.begin(); i != buffSplit.end(); ++i){
        
            if(i->second >= 7){
                result[i->first] = i->second;
            }
        }
        cout << "Итоговый список: \n\t";
        for(auto i = result.begin(); i != result.end(); ++i){
            cout << "Слово: " << i->first << " Частота: " << i->second;
        }
    }
};


// #############################################
// ################## TASK III #################
// #############################################
struct Book{

    string name, author;
    int year;
};

class task3{
private:
    vector<Book> books;

    
public:
    vector<string> split(string str, char symb = ' '){
        vector<string> result;
        string buffer;
        for(char i:str){
            if(i == symb){
                result.push_back(buffer);
                buffer.clear();
            } else buffer += i;
        }
        return result;
    }
    void add(Book book){
        books.push_back(book);
    }

    void searchYear(int f, int e){
        vector<Book> result;
        for(Book i: books)  {
            if(i.year >= f && i.year <= e) {
                result.push_back(i);
            }
        }
            
        print(result);
    }
    void print(){
        print(books);
    }
    void print(const vector<Book>& selBooks){
        if (selBooks.empty()) {
            cout << "Таблица пуста.\n";
            return;
        }

        cout << left << setw(15) << "Наименование" << setw(10) << "Автор" << setw(20) << "Год";

        for (const auto& book : selBooks) {
                cout << left << setw(15) << book.name << setw(10) << book.author << setw(20) << book.year << endl;
        }
    }
    
    // SORTDS
    void sortYear(char sp = '>'){
        
        if(sp == '>'){
            sort(books.begin(),books.end(), validatorYearP);
        }
        if(sp == '<'){
            sort(books.begin(),books.end(), validatorYearM);
        }
    }
    void sortName(char sp = '>') {
        if(sp == '>'){
            sort(books.begin(),books.end(), validatorNameP);
        }
        if(sp == '<'){
            sort(books.begin(),books.end(), validatorNameM);
        }
        
    }
    void sortAuthor(char sp = '>') {
        if(sp == '>'){
            sort(books.begin(),books.end(), validatorAuthorP);
        }
        if(sp == '<'){
            sort(books.begin(),books.end(), validatorAuthorM);
        }
        
    }

     //VALIDATORS
    static bool validatorYearP(const Book& book1,const Book& book2)   {return book1.year   < book2.year;  }
    static bool validatorAuthorP(const Book& book1,const Book& book2) {return book1.author < book2.author;}
    static bool validatorNameP(const Book& book1,const Book& book2)   {return book1.name   < book2.name;  }
    static bool validatorYearM(const Book& book1,const Book& book2)   {return book1.year   > book2.year;  }
    static bool validatorNameM(const Book& book1,const Book& book2)   {return book1.name   > book2.name;  }
    static bool validatorAuthorM(const Book& book1,const Book& book2) {return book1.author > book2.author;}
    
};



// #############################################
// ################## TASK IV ##################
// #############################################
class task4{
public:
    class Card{
    private:
        int cardNominal = 0;
        string cardRank = "1";
        char cardSuit = 'S';

    public:
        Card(int nominal, string rank, char suit): cardNominal(nominal), cardRank(rank), cardSuit(suit)  {}
        int    retNominal()const{ return cardNominal;}
        string retRank()   const{return cardRank;}
        char   retSuit()   const{return cardSuit;}
        friend ostream& operator<<(ostream& os, const Card& c){
            os << c.retRank() << c.retSuit();
            return os;
        }
        
    };
    class BustException: public exception{
        public:
            const char* what() const noexcept override {
                return "bust";
            }
        };
    class Desk {
    private:
        vector<Card> cards;
    public:
        Desk() {
            vector<pair<string,int>> ranks = {
                {"2",2}, {"3",3}, {"4",4}, {"5",5}, {"6",6}, 
                {"7",7}, {"8",8},{"9",9}, {"10", 10}, 
                {"J", 10}, {"K", 10}, {"A", 11}, {"Q", 10}
            };
            char suits[] = {'S', 'H', 'D', 'C'};

            for(int i = 0; i < 4; i++){
                for(char s: suits){
                    for (auto r : ranks){
                        cards.emplace_back(r.second, r.first, s);
                    }
                }
            } 
            shuffle(cards.begin(), cards.end(), random_device());       
        }
        Card draw(){
            Card c = cards.back();
            if(cards.empty()) throw runtime_error("Deck empty");
            cards.pop_back();
            return c;
        }
    };
    class Hand {
    public:
        vector<Card> cards;
        void add(Card c){
            cards.push_back(c);
        }
        bool bust(){
            return summ() > 21;
        }
        int summ(){
            int sum = 0;
            int aces = 0;

            for(auto &c:cards){
                sum+= c.retNominal();
                if(c.retRank() == "A") aces++;


            }
            while(sum > 21 && aces > 0 ){
                sum -= 10;
                aces--;
            }
            return sum;

        }

        
    };
    class Player{
    public:
        Hand hand;
    };
    class Dealer {
    public: 
        Hand hand;

        auto shouldHit(){
            return hand.summ() < 17;

        }
    };


};

class initMetod{
public:
	void lab5Task1(){
	    cout << "Лабораторная работа №5 Задание 2\n";

	    DataT<int> intManager(10);
	    intManager.push(5);
	    intManager.push(10);
	    cout << "int peek: " << intManager.peek() << endl;
	    cout << "int pop: " << intManager.pop() << endl;
	    
	    DataT<char> charManager(10);
	    charManager.push('a');
	    charManager.push('?');
	    charManager.push('B');
	    cout << "char popUpper: " << charManager.popUpper() << endl;
	    cout << "char popLower: " << charManager.popLower() << endl;
	    
	    
	}
    void lab5Task2(){
        cout << "Лабораторная работа №5 Задание 2\n ";
        cout << "Вывод: \n";
        task2 data;
        data.print();

    }
    void lab5Task3(){
        cout << "Лабораторная работа №5 Задание 2\n ";
        task3 collection;
        while(true){
            cout << "Доступные действия:\n\t1. Вывести таблицу\n\t2. Сортировка таблицы\b\t3. Добавить запись\n\t4. Поиск\n\t5.Выход\nДествие: ";
            int var;
            cin >> var;
            switch(var){

            case 1:
                collection.print();
                break;
            case 2:
                cout << "Доступная сортировка:\n\t1.По имени\n\t2.По авторам\n\t3. По году выпуска\nВид сортировки: ";
                int ddvar;
                cin >> ddvar;
                if(ddvar == 1){
                    cout <<"Каким образом сортировать? \n\t1. По возврастанию\n\t2. По убыванию\n\t:>";
                    int thvar;
                    cin >> thvar;
                    if (thvar == 1) collection.sortName('>');
                    if (thvar == 2) collection.sortName('<');

                }
                if(ddvar == 2){
                    cout <<"Каким образом сортировать? \n\t1. По возврастанию\n\t2. По убыванию\n\t:>";
                    int thvar;
                    cin >> thvar;
                    if (thvar == 1) collection.sortAuthor('>');
                    if (thvar == 2) collection.sortAuthor('<');

                }
                if(ddvar == 3){
                    cout <<"Каким образом сортировать? \n\t1. По возврастанию\n\t2. По убыванию\n\t:>";
                    int thvar;
                    cin >> thvar;
                    if (thvar == 1) collection.sortYear('>');
                    if (thvar == 2) collection.sortYear('<');
                }
                break;
            case 3:
                string n;
                
                Book nbook;
                cout << "Добавление записи: \n\tНаименование:"; cin >> nbook.name;
                cout << "\tАвтор: "      ; cin >> nbook.author;
                cout << "\tГод выпуска: "; cin >> n; nbook.year = stoi(n);
                collection.add(nbook);
                break;

            case 4:
                int thr[2] = {};
                string range;
                cout << "Период(формат начало-конец): "; cin >> range;
                vector<string> parts = collection.split(range, '-');
                thr[0] = stoi(parts[0]);
                thr[1] = stoi(parts[1]);

                cout << "Найдено: " << endl;
                collection.searchYear(thr[0],thr[1]);
                break;

            case 5: break;
            }


        }
    }
    void lab5Task4(){
        cout << "Лабораторная работа №5 Задание 2\n";
        task4::Desk desk;
        task4::Player player;
        task4::Dealer dealer;
        try {
            // geter card for player
            player.hand.add(desk.draw());
            player.hand.add(desk.draw());
            //getter card for dealer
            dealer.hand.add(desk.draw());
            dealer.hand.add(desk.draw());
            // player
            while(true){
                cout << "Игрок: " << player.hand.summ() << endl;

                if(player.hand.bust()) throw task4::BustException();

                int c;
                cout << "взять карту(1) или пропуск(2): ";
                cin >> c;

                if(c == 1){
                    player.hand.add(desk.draw());

                } else if(c == 2){
                    break;
                } else{
                    cout << "неверная комманда, попробуйте снова";
                }

            }
            // dealer
            while(dealer.shouldHit()){
                dealer.hand.add(desk.draw());

            }
            int vals[2] = {player.hand.summ(), dealer.hand.summ()};

            cout << "Значения: \n   Игрок:" << vals[0] << "   Дилер" << vals[1] << endl << "Итог: ";

            if (vals[0] > 21)            cout <<  "мгновенное поражение \n";
            else if (vals[1] > 21)       cout << "победа \n";
            else if (vals[0] > vals[1])  cout << "победа\n";
            else if (vals[0] == vals[1]) cout << "ничья \n";
            else                         cout << "поражение\n";

        } catch (task4::BustException&){
            cout << "Не повезло, BustException";
        }
    }
};

