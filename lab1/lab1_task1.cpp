#include <iostream>
#include <iomanip>

int main() {
    const int COUNT = 10;
    double* numbers = new double[COUNT];
        
    std::cout << "\nЭлементы массива и их адреса:\n";
    for (int index = 0; index < COUNT; ++index) {
        std::cout << "numbers[" << index << "] = " << std::fixed << std::setprecision(3) 
                  << numbers[index] << " | Адрес: " << &numbers[index] << std::endl;
    }
    
    std::cout << "\nНачальный адрес массива: " << numbers << std::endl;
    
    std::cout << "\nСмещение элементов относительно начала массива:\n";
    for (int index = 0; index < COUNT; ++index) {
        size_t offset = reinterpret_cast<char*>(&numbers[index]) - reinterpret_cast<char*>(numbers);
        std::cout << "numbers[" << index << "]: Адрес " << &numbers[index] 
                  << " | Смещение: " << offset << " байт";
        std::cout << " (" << offset / sizeof(double) << " позиций)" << std::endl;
    }
    
    delete[] numbers;
    
    return 0;
}
