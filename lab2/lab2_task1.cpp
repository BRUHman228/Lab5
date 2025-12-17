#include <iostream>
#include <string>
using namespace std;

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
    
    virtual ~Publication() {}
};

class Book : public Publication {
private:
    int pages;
    
public:
    void getdata() override {
        Publication::getdata();
        cout << "Введите количество страниц: ";
        cin >> pages;
        cin.ignore();
    }
    
    void putdata() const override {
        Publication::putdata();
        cout << "Количество страниц: " << pages << endl;
    }
};

class Tape : public Publication {
private:
    float playingTime;
    
public:
    void getdata() override {
        Publication::getdata();
        cout << "Введите время записи (в минутах): ";
        cin >> playingTime;
        cin.ignore();
    }
    
    void putdata() const override {
        Publication::putdata();
        cout << "Время записи: " << playingTime << " минут" << endl;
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
