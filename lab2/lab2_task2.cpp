#include <iostream>
#include <iostream>
#include <string>
using namespace std;

// Класс для учета продаж
class Sales {
protected:
    int quantity[3];    
    float totalSales[3]; 
    float price;         
    
public:
    Sales() : price(0.0f) {
        for (int i = 0; i < 3; i++) {
            quantity[i] = 0;
            totalSales[i] = 0.0f;
        }
    }
    
    void setPrice(float p) {
        price = p;
    }
    
    void getSalesData() {
        cout << "Введите количество проданных копий за последние 3 месяца:" << endl;
        for (int i = 0; i < 3; i++) {
            cout << "Месяц " << i + 1 << ": ";
            cin >> quantity[i];
            totalSales[i] = quantity[i] * price; 
        }
        cin.ignore();
    }
    
    void putSalesData() const {
        cout << "Продажи за последние 3 месяца:" << endl;
        for (int i = 0; i < 3; i++) {
            cout << "Месяц " << i + 1 << ": " << quantity[i] << " шт. = " 
                 << totalSales[i] << " руб." << endl;
        }
    }
};

class Publication {
protected:
    string title;
    float price;
    
public:
    Publication() : title(""), price(0.0f) {}
    
    virtual void getdata() {
        cout << "Введите название: ";
        getline(cin, title);
        cout << "Введите цену: ";
        cin >> price;
        cin.ignore();
    }
    
    virtual void putdata() const {
        cout << "Название: " << title << endl;
        cout << "Цена: " << price << " руб." << endl;
    }
    
    float getPrice() const {
        return price;
    }
    
    virtual ~Publication() {}
};


class Book : public Publication, public Sales {
private:
    int pages;
    
public:
    void getdata() override {
        Publication::getdata();
        cout << "Введите количество страниц: ";
        cin >> pages;
        cin.ignore();
        Sales::setPrice(getPrice()); 
        Sales::getSalesData();
    }
    
    void putdata() const override {
        Publication::putdata();
        cout << "Количество страниц: " << pages << endl;
        Sales::putSalesData();
    }
};


class Tape : public Publication, public Sales {
private:
    float playingTime;
    
public:
    void getdata() override {
        Publication::getdata();
        cout << "Введите время записи (в минутах): ";
        cin >> playingTime;
        cin.ignore();
        Sales::setPrice(getPrice()); 
        Sales::getSalesData();
    }
    
    void putdata() const override {
        Publication::putdata();
        cout << "Время записи: " << playingTime << " минут" << endl;
        Sales::putSalesData();
    }
};

int main() {
   
    Book book;
    cout << "Введите данные о книге:" << endl;
    book.getdata();
    
    Tape tape;
    cout << "\nВведите данные об аудиозаписи:" << endl;
    tape.getdata();
    
    cout << "\n=== Введенные данные ===" << endl;
    cout << "\nКнига:" << endl;
    book.putdata();
    
    cout << "\nАудиозапись:" << endl;
    tape.putdata();
    
    return 0;
}
