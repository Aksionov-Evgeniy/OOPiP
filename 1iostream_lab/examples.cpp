//Example №1. Использование флагов выравнивания
#include <iostream>
using namespace std;
void Ex1() {
cout.setf(ios::right);
cout.width(100);
cout<<"Этот текст выровнен по правому краю"<<endl;
cout.unsetf(ios::right);//вернуться к прежнему форматированию
cout<<"Этот текст выровнен по левому краю"<<endl;
}

//Example №2. Использование флагов форматирования и манипуляторов
#include <iostream>
#include <iomanip>
void Ex2() {
const long double result = std::acos(-1.L);
std::cout<<std::fixed<<"Точность, устанавливаемая по умолчанию(6): "<<result<<'\n' << "установка точности с помощью функции std::setprecision(10):"<<std::setprecision(10)<<result<<'\n' << "установка максимальной точности:"<<std::setprecision(std::numeric_limits<long double>::digits10)<<result<<'\n';
double newResult = -2646693125139304345. / 842468587426513207.;
std::cout<<std::setiosflags(std::ios::fixed)<<std::setprecision(0)<<newResult<<'\n';
std::cout<<std::showpoint<<newResult<<'\n';
std::cout<<"Left fill:\n"<<std::left<<std::setfill(' ')
<< std::setw(12)<<-1.23<<'\n'
<< std::setw(12)<<std::hex<<std::showbase<<255<<std::endl;
std::cout<<"Internal fill:\n"<<std::internal
<< std::setw(12)<<std::setprecision(3)<<-1.23<<'\n'
<< std::setw(12)<<255<<"\n";
std::cout<<"Right fill:\n"<<std::right
<< std::setw(15)<<-1.23<<'\n'
<< std::setw(15)<<std::hex<<std::noshowbase<<255<< '\n';
}

//Example №3. Анализ состояния потока
#include <iostream>
using namespace std;
void Ex3() {
int i;
while (true) {
cout<<"Введите целое число: ";
cin >> i;
if (cin.good()) {//если нет ошибок
break;
} //выйти из цикла
cin.clear();//Очистить биты ошибок
cout<<"Неправильный вод данных\n";
cin.ignore(10, '\n');//удалить из потока 10 символов до знака перехода на новую строку
}
cout<<"Целое число: "<<i;
}

//Example №4. Сбрасывание флага skipws при считывании чисел
#include <iostream>
using namespace std;
void Ex4() {
int i;
while (true) {
cout<<"Введите целое число: ";
cin.unsetf(ios::skipws);//не игнорировать разделители
cin >> i;
if (cin.good()) {//если нет ошибок
break;
}//выйти из цикла
cin.clear();//Очистить биты ошибок
cout<<"Неправильный ввод данных\n";
cin.ignore(10, '\n');//Удалить разделитель строк
}
cout<<"целое число: "<<i;//целое без ошибок
}

//Example №5. Использование флага skipws при считывании строк
#include <iostream>
#include <sstream>
using namespace std;
void Ex5() {
string s1, s2, s3;
std::istringstream ("Phrases for Anywhere")>> s1 >> s2 >> s3;
std::cout<<"Default behavior: s1="<<s1<<",s2="<<s2<<",s3="<<s3<<'\n';
std::istringstream ("Different Phrases for")>> std::noskipws >> s1 >> s2 >> s3;
std::cout<<"noskipws behavior: s1="<<s1<<",s2="<<s2<<",s3="<<s3<<'\n';
}

//Example №6. Контроль ввода данных с клавиатуры
#include <iostream>
#include <string>
#include <cstdlib>//для функций atoi(), atof()
using namespace std;
int isFeet(string);
class Distance {//Класс английских расстояний
int feet;
float inches;
public:
Distance() { feet = 0; inches = 0.0; }
Distance(int feet, float inches) { this->feet = feet; this->inches = inches; }
void showDist() { cout<<feet<<"\'-"<<inches<<'\"'; }
void getDist();//метод получения длины у пользователя
};
void Distance::getDist() {
string inStr;
while (true) {//цикл проверки футов
cout<<"Введите количество футов: ";
cin.unsetf(ios::skipws);//не пропускать разделители
cin >> inStr;//получить футы как строку
if (isFeet(inStr)) {//правильное ли введенное значение?
cin.ignore(10, '\n');//убрать лишние символы из потока ввода
feet = atoi(inStr.c_str());//перевести строку в целое число
break;//выход из цикла 'while'
}
cin.ignore(10, '\n');
cout<<"Футы должны быть целым числом и меньше 1000\n";
}
while (true) {//цикл проверки дюймов
cout<<"Введите количество дюймов: ";
cin.unsetf(ios::skipws);//не пропускать разделители
cin >> inches;//получить дюймы как тип float
if (inches >= 12.0 || inches < 0.0) {
cout<<"Дюймы должны быть между 0.0 и 11.99\n";
cin.clear(ios::failbit);//установить флаг ошибки
}
if (cin.good()) {
cin.ignore(10, '\n');
break;//Ввод корректный, выйти из 'while'
}
cin.clear();//ошибка ввода; очистить статус ошибки
cin.ignore(10, '\n');
cout<<"Неверно введены дюймы\n";
}
}
int isFeet(string inStr) {
int inStrLength = inStr.size();//получить длину строки
if (inStrLength == 0 || inStrLength > 5)
return 0;
for (int j = 0; j < inStrLength; j++)//проверка символов строки
if ((inStr[j] < '0' || inStr[j] > '9'))
return 0;//строка неправильных футов
float feetValue = atof(inStr.c_str());//перевод строки в double
if (feetValue < -999.0 || feetValue > 999.0)
return 0; //неправильное значение футов
return 1;//правильное значение футов
}
void Ex6() {
Distance distance;//создать объект Distance
char userData;
do {
distance.getDist();//получить его значение
cout<<"\nРасстояние равно ";
distance.showDist();//вывести значение полученного расстояния
cout<<"\nЕще раз (y/n)? ";
cin >> userData;
cin.ignore(10, '\n');
} while (userData != 'n');
}

int main() {
    int choice = -1;

    do
    {
        cout << "\n1. Example №1" << endl;
        cout << "2. Example №2" << endl;
        cout << "3. Example №3" << endl;
        cout << "4. Example №4" << endl;
        cout << "5. Example №5" << endl;
        cout << "6. Example №6" << endl;
        cout << "0. Exit\n" << endl;

        cout << "your choice: ";
        cin >> choice;
        cout << endl;
        cin.ignore();

        switch (choice)
        {
        case 1:
            Ex1();
            break;
        case 2:
            Ex2();
            break;
        case 3:
            Ex3();
            break;
        case 4:
            Ex4();
            break;
        case 5:
            Ex5();
            break;
        case 6:
            Ex6();
            break; 
        case 0:
            break;       
        default:
            cout << "Try again" << endl;
            break;
        }
    } while (choice != 0);
    
}