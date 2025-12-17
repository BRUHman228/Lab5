#include <iostream>
#include <vector>
#include <string>
#include <memory>

// Bazovyy klass Element
class Element {
protected:
    std::string name;
    double mass;
    Element(const std::string& n, double w) : name(n), mass(w) {}
public:
    virtual ~Element() = default;
    virtual void display() const {
        std::cout << "Komponent: " << name << ", Massa: " << mass << " kg" << std::endl;
    }
    virtual double getFullMass() const {
        return mass;
    }
    template<typename T, typename... Args>
    friend std::shared_ptr<T> makeItem(Args&&... args);
};

// Klass Konstruktsiya (nasleduyetsya ot Element)
class Konstruktsiya : public Element {
protected:
    std::vector<std::shared_ptr<Element>> parts;
    Konstruktsiya(const std::string& n, double w) : Element(n, w) {}
public:
    void addPart(std::shared_ptr<Element> part) {
        parts.push_back(part);
    }
    void display() const override {
        std::cout << "Konstruktsiya: " << name << ", Osnovnaya massa: " << mass << " kg" << std::endl;
        std::cout << "Chasti (" << parts.size() << "):" << std::endl;
        for (const auto& part : parts) {
            std::cout << " * ";
            part->display();
        }
    }
    double getFullMass() const override {
        double total = mass;
        for (const auto& part : parts) {
            total += part->getFullMass();
        }
        return total;
    }
    template<typename T, typename... Args>
    friend std::shared_ptr<T> makeItem(Args&&... args);
};

// Shablonnaya funktsiya dlya sozdaniya obektov
template<typename T, typename... Args>
std::shared_ptr<T> makeItem(Args&&... args) {
    return std::shared_ptr<T>(new T(std::forward<Args>(args)...));
}

int main() {
    std::vector<std::shared_ptr<Element>> container;

    // Sozdayem komponenty i konstruktsii
    auto screw = makeItem<Element>("Vint M8", 0.08);
    auto fastener = makeItem<Element>("Krepezh M8", 0.12);
    auto spacer = makeItem<Element>("Prokladka 8mm", 0.015);
    auto axle = makeItem<Element>("Os 6200", 0.42);
    auto driveUnit = makeItem<Konstruktsiya>("Privodnoy blok", 1.8);

    driveUnit->addPart(screw);
    driveUnit->addPart(fastener);
    driveUnit->addPart(spacer);
    driveUnit->addPart(axle);

    auto base = makeItem<Element>("Osnova alyuminievaya", 4.5);
    auto engine = makeItem<Element>("Dvigatel postoyannogo toka", 2.8);
    auto equipment = makeItem<Konstruktsiya>("Obrabatyvayushchiy apparat", 12.0);

    equipment->addPart(base);
    equipment->addPart(engine);
    equipment->addPart(driveUnit);

    // Pomeshchaem vse v konteyner
    container.push_back(screw);
    container.push_back(fastener);
    container.push_back(spacer);
    container.push_back(axle);
    container.push_back(driveUnit);
    container.push_back(base);
    container.push_back(engine);
    container.push_back(equipment);

    // Vyvodim informatsiyu o vsekh obektakh
    std::cout << "=== SPISOK VSEKH KOMPONENTOV ===" << std::endl;
    for (size_t index = 0; index < container.size(); ++index) {
        std::cout << "Komponent " << (index + 1) << ": ";
        container[index]->display();
        std::cout << "Polnaya massa: " << container[index]->getFullMass() << " kg" << std::endl;
        std::cout << "----------------------------" << std::endl;
    }

    return 0;
}
