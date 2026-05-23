#ifndef CIRCULAR_BUFFER_H
#define CIRCULAR_BUFFER_H

#include <iostream>
#include <stdexcept>

template <typename T>
class CircularBuffer {
private:
    T* buffer;          // Динамічний масив для зберігання елементів
    size_t capacity;    // Максимальний розмір буфера
    size_t head;        // Індекс елемента, який буде зчитуватися наступним
    size_t tail;        // Індекс, куди буде записуватися новий елемент
    size_t count;       // Поточна кількість елементів у буфері

public:
    // Конструктор
    CircularBuffer(size_t size) : capacity(size), head(0), tail(0), count(0) {
        if (size == 0) {
            throw std::invalid_argument("Buffer capacity must be greater than 0");
        }
        buffer = new T[size];
    }

    // Деструктор
    ~CircularBuffer() {
        delete[] buffer;
    }

    // Запис у буфер (згідно з ТЗ)
    void write(const T& item) {
        if (is_full()) {
            // Якщо буфер повний, новий елемент затирає найстаріший (той, на який вказує head)
            buffer[tail] = item;
            tail = (tail + 1) % capacity;
            head = (head + 1) % capacity; // Зсуваємо head, бо старий елемент втрачено
            // count залишається рівним capacity, бо один елемент додали, один стерли
        }
        else {
            // Якщо є вільне місце
            buffer[tail] = item;
            tail = (tail + 1) % capacity;
            count++;
        }
    }

    // Читання з буфера (згідно з ТЗ)
    T read() {
        if (is_empty()) {
            throw std::underflow_error("Cannot read from empty buffer");
        }

        T item = buffer[head];
        head = (head + 1) % capacity;
        count--;

        return item;
    }

    // Перевірка на заповненість (згідно з ТЗ)
    bool is_full() const {
        return count == capacity;
    }

    // Перевірка на порожнечу (згідно з ТЗ)
    bool is_empty() const {
        return count == 0;
    }

    // Додаткові корисні методи (можна залишити для main)
    size_t get_count() const { return count; }
    size_t get_capacity() const { return capacity; }

    void clear() {
        head = 0;
        tail = 0;
        count = 0;
    }
};

#endif