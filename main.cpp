#include "circular_buffer.h"
#include <iostream>

int main() {
    CircularBuffer<int> buffer(5);

    std::cout << "Is empty: " << buffer.is_empty() << std::endl;
    std::cout << "Is full: " << buffer.is_full() << std::endl;

    buffer.write(10);
    buffer.write(20);
    buffer.write(30);
    std::cout << "Added 3 elements" << std::endl;
    std::cout << "Count: " << buffer.get_count() << std::endl;

    buffer.write(40);
    buffer.write(50);
    std::cout << "Buffer is now full: " << buffer.is_full() << std::endl;

    buffer.write(60);
    std::cout << "After overwrite - head shifted, first element lost" << std::endl;
    std::cout << "Count: " << buffer.get_count() << std::endl;

    std::cout << "\nReading elements:" << std::endl;
    while (!buffer.is_empty()) {
        std::cout << buffer.read() << " ";
    }
    std::cout << std::endl;

    std::cout << "Buffer empty: " << buffer.is_empty() << std::endl;

    return 0;
}