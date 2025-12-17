#include <iostream>
#include <vector>
#include <memory>
#include <random>
#include <ctime>
#include <sstream>
#include <string>

// Bazovyy klass Unit
class Unit {
protected:
    int identifier;
    Unit(int id) : identifier(id) {}
public:
    virtual ~Unit() {
        std::cout << "Unichtozhenie Unit s ID: " << identifier << std::endl;
    }
    virtual void showData() const {
        std::cout << "Tip Unit, Identifikator: " << identifier << std::endl;
    }
    virtual void perform() const {
        std::cout << "Vypolnenie Unit dlya ID: " << identifier << std::endl;
    }
    virtual Unit* duplicate() const {
        return new Unit(*this);
    }
    static Unit* generateUnit(int id) {
        return new Unit(id);
    }
};

// Proizvodnyy klass Complex
class Complex : public Unit {
protected:
    std::string tag;
    Complex(int id, const std::string& t) : Unit(id), tag(t) {}
public:
    ~Complex() override {
        std::cout << "Unichtozhenie Complex s ID: " << identifier << ", Tag: " << tag << std::endl;
    }
    void showData() const override {
        std::cout << "Tip Complex, Identifikator: " << identifier << ", Tag: " << tag << std::endl;
    }
    void perform() const override {
        std::cout << "VIPOLNENIE COMPLEX - ID: " << identifier << ", Tag: " << tag << std::endl;
    }
    void complexSpecific() const {
        std::cout << "Spetsialnaya funktsiya Complex! Tag: " << tag << std::endl;
    }
    Unit* duplicate() const override {
        return new Complex(*this);
    }
    static Complex* generateComplex(int id, const std::string& tag) {
        return new Complex(id, tag);
    }
};

// Funktsiya dlya dobavleniya v arkhiv
void archiveInsert(std::vector<Unit*>& archive, Unit* object) {
    archive.push_back(object);
}

// Vspomogatelnaya funktsiya dlya preobrazovaniya chisla v stroku
std::string convertToString(int value) {
    std::stringstream ss;
    ss << value;
    return ss.str();
}

// Funktsiya dlya sozdaniya sluchaynykh elementov
Unit* generateRandomElement() {
    static std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)));
    static std::uniform_int_distribution<int> idGenerator(500, 8500);
    static std::uniform_int_distribution<int> typeChooser(0, 1);

    int elementId = idGenerator(rng);
    if (typeChooser(rng) == 0) {
        return Unit::generateUnit(elementId);
    }
    else {
        static const std::string tags[] = { "Fire", "Water", "Earth", "Air", "Metal", "Wood", "Light", "Dark" };
        static std::uniform_int_distribution<int> tagChooser(0, 7);
        std::string elementTag = tags[tagChooser(rng)] + "_" + convertToString(elementId % 89 + 10);
        return Complex::generateComplex(elementId, elementTag);
    }
}

int main() {
    std::vector<Unit*> elementArchive;

    std::cout << "=== GENERATSIYA SISTEMNYKH ELEMENTOV ===" << std::endl;
    for (int cycle = 0; cycle < 12; ++cycle) {
        Unit* created = generateRandomElement();
        std::cout << "Sozdan element: ";
        created->showData();
        archiveInsert(elementArchive, created->duplicate());
        delete created;
    }

    std::cout << "\n=== DEMONSTRATSIYA RAZLICHIY ===" << std::endl;
    for (size_t pos = 0; pos < elementArchive.size(); ++pos) {
        std::cout << "Element " << (pos + 1) << " v arkhive:" << std::endl;
        std::cout << " showData(): ";
        elementArchive[pos]->showData();
        std::cout << " perform(): ";
        elementArchive[pos]->perform();

        Complex* complexCheck = dynamic_cast<Complex*>(elementArchive[pos]);
        if (complexCheck) {
            std::cout << " complexSpecific(): ";
            complexCheck->complexSpecific();
        }
        else {
            std::cout << " Eto obyknovennyy Unit - complexSpecific otsutstvuet" << std::endl;
        }
        std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
    }

    std::cout << "=== ZAVERSHENIE RABOTY ===" << std::endl;
    for (size_t j = 0; j < elementArchive.size(); ++j) {
        delete elementArchive[j];
    }
    elementArchive.clear();

    std::cout << "Pamyat polnostyu ochishchena!" << std::endl;
    return 0;
}
