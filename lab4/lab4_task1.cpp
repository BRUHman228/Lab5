#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <memory>

// Base class for program errors
class ProgramError : public std::exception {
protected:
    std::string message;

public:
    ProgramError(const std::string& msg = "Program error") : message(msg) {}

    virtual const char* what() const noexcept override {
        return message.c_str();
    }

    virtual ~ProgramError() = default;
};

// Class for "not enough memory" error
class MemoryError : public ProgramError {
public:
    MemoryError(const std::string& msg = "Not enough memory")
        : ProgramError(msg) {
    }
};

// Base class for input/output errors
class IOError : public ProgramError {
public:
    IOError(const std::string& msg = "Input/output error")
        : ProgramError(msg) {
    }
};

// Class for file read error
class FileReadError : public IOError {
public:
    FileReadError(const std::string& msg = "File read error")
        : IOError(msg) {
    }
};

// Class for file write error
class FileWriteError : public IOError {
public:
    FileWriteError(const std::string& msg = "File write error")
        : IOError(msg) {
    }
};

// Template class for storing array of pointers
template<typename T>
class PointerArray {
private:
    std::vector<T*> data;
    size_t size;

public:
    // Constructor
    PointerArray(size_t initialSize = 0) : size(initialSize) {
        if (initialSize > 0) {
            data.resize(initialSize, nullptr);
        }
    }

    // Destructor
    ~PointerArray() {
        clear();
    }

    // Clear array (without deleting objects)
    void clear() {
        data.clear();
        size = 0;
    }

    // Add pointer
    void add(T* ptr) {
        data.push_back(ptr);
        size++;
    }

    // Get size
    size_t getSize() const {
        return size;
    }

    // Overload [] operator for accessing elements
    T*& operator[](size_t index) {
        if (index >= size) {
            throw std::out_of_range("Index out of array bounds");
        }
        return data[index];
    }

    // Const version of [] operator
    const T* operator[](size_t index) const {
        if (index >= size) {
            throw std::out_of_range("Index out of array bounds");
        }
        return data[index];
    }

    // Method for demonstrating underflow_error
    T* popBack() {
        if (size == 0) {
            throw std::underflow_error("Attempt to remove element from empty array");
        }
        T* last = data.back();
        data.pop_back();
        size--;
        return last;
    }

    // Remove by index
    void remove(size_t index) {
        if (index >= size) {
            throw std::out_of_range("Index out of array bounds");
        }
        if (size == 0) {
            throw std::underflow_error("Attempt to remove element from empty array");
        }
        data.erase(data.begin() + index);
        size--;
    }
};

// Example class for demonstration
class DemoClass {
private:
    std::string name;
    int value;

public:
    DemoClass(const std::string& n = "", int v = 0) : name(n), value(v) {}

    void display() const {
        std::cout << "DemoClass: " << name << " = " << value << std::endl;
    }

    void setValue(int v) { value = v; }
    int getValue() const { return value; }
    std::string getName() const { return name; }
};

// Another example class for demonstrating template work
class AnotherClass {
private:
    double data;

public:
    AnotherClass(double d = 0.0) : data(d) {}

    void show() const {
        std::cout << "AnotherClass data: " << data << std::endl;
    }

    void multiply(double factor) {
        data *= factor;
    }
};

// Function for demonstrating exception hierarchy
void demonstrateExceptions() {
    std::cout << "\n=== Demonstration of exception hierarchy ===\n" << std::endl;

    try {
        throw MemoryError();
    }
    catch (const ProgramError& e) {
        std::cout << "Caught ProgramError exception: " << e.what() << std::endl;
    }

    try {
        throw FileReadError("Failed to read config.txt");
    }
    catch (const IOError& e) {
        std::cout << "Caught IOError exception: " << e.what() << std::endl;
    }

    try {
        throw FileWriteError();
    }
    catch (const ProgramError& e) {
        std::cout << "Caught ProgramError exception: " << e.what() << std::endl;
    }
}

// Function for demonstrating template class with DemoClass
void demonstrateWithDemoClass() {
    std::cout << "\n=== Demonstration with DemoClass ===\n" << std::endl;

    PointerArray<DemoClass> demoArray;

    // Create several objects
    DemoClass* obj1 = new DemoClass("First", 10);
    DemoClass* obj2 = new DemoClass("Second", 20);
    DemoClass* obj3 = new DemoClass("Third", 30);

    // Add pointers to array
    demoArray.add(obj1);
    demoArray.add(obj2);
    demoArray.add(obj3);

    std::cout << "Array size: " << demoArray.getSize() << std::endl;

    // Use overloaded [] operator
    std::cout << "\nAccessing elements via operator[]:" << std::endl;
    for (size_t i = 0; i < demoArray.getSize(); i++) {
        demoArray[i]->display();
    }

    // Modification via operator[]
    demoArray[1]->setValue(25);
    std::cout << "\nAfter changing second element:" << std::endl;
    demoArray[1]->display();

    // Demonstration of underflow_error
    try {
        std::cout << "\nDemonstration of underflow_error:" << std::endl;
        PointerArray<DemoClass> emptyArray;
        emptyArray.popBack(); // Should throw exception
    }
    catch (const std::underflow_error& e) {
        std::cout << "Caught underflow_error exception: " << e.what() << std::endl;
    }

    // Clean up memory
    delete obj1;
    delete obj2;
    delete obj3;
}

// Function for demonstrating template class with AnotherClass
void demonstrateWithAnotherClass() {
    std::cout << "\n=== Demonstration with AnotherClass ===\n" << std::endl;

    PointerArray<AnotherClass> anotherArray(3);

    // Create and add objects
    anotherArray[0] = new AnotherClass(1.5);
    anotherArray[1] = new AnotherClass(2.7);
    anotherArray[2] = new AnotherClass(3.9);

    std::cout << "Array size: " << anotherArray.getSize() << std::endl;

    // Use overloaded [] operator
    std::cout << "\nArray contents:" << std::endl;
    for (size_t i = 0; i < anotherArray.getSize(); i++) {
        anotherArray[i]->show();
    }

    // Modification via operator[]
    anotherArray[0]->multiply(2.0);
    std::cout << "\nAfter multiplying first element by 2:" << std::endl;
    anotherArray[0]->show();

    // Demonstration of removal and underflow_error
    try {
        std::cout << "\nRemoving elements:" << std::endl;
        std::cout << "Removing element with index 1" << std::endl;
        delete anotherArray[1];
        anotherArray.remove(1);

        std::cout << "Trying to remove element with index 5:" << std::endl;
        anotherArray.remove(5); // Should throw out_of_range
    }
    catch (const std::out_of_range& e) {
        std::cout << "Caught out_of_range exception: " << e.what() << std::endl;
    }

    // Clean up memory
    for (size_t i = 0; i < anotherArray.getSize(); i++) {
        if (anotherArray[i] != nullptr) {
            delete anotherArray[i];
        }
    }
}

int main() {
    std::cout << "Program for demonstrating error class hierarchy and template class" << std::endl;

    // Demonstration of exception hierarchy
    demonstrateExceptions();

    // Demonstration of template class work with different types
    demonstrateWithDemoClass();
    demonstrateWithAnotherClass();

    // Additional demonstration of access errors
    std::cout << "\n=== Additional demonstration of access errors ===\n" << std::endl;

    try {
        PointerArray<int> intArray;
        intArray.add(new int(42));

        std::cout << "Trying to access element with index 10:" << std::endl;
        int* value = intArray[10]; // Should throw out_of_range
    }
    catch (const std::out_of_range& e) {
        std::cout << "Caught out_of_range exception: " << e.what() << std::endl;
    }

    std::cout << "\nProgram completed successfully!" << std::endl;
    return 0;
}
