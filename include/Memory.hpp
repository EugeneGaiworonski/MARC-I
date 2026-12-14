/**
 * @file Memory.hpp
 * @brief Оперативная память MARC-I на 16 машинных слов.
 */

#pragma once

#include <array>
#include <vector>
#include "Types.hpp"

namespace marc {
	class Memory {
	private:
		std::array<Word, MEM_SIZE> mem{};	// Хранилище на 16 слов (инициализация {} гарантирует заполнение нулями при создании)
	public:
// Стандартный конструктор от компилятора (пустое тело {} в .cpp не нужно,
// так как обнуление массива уже задано при объявлении поля mem{})
		Memory() = default;

// Чтение слова по адресу (при выходе за 0x0..0xF бросает std::out_of_range)
		Word read(Address) const;  

// Запись слова по адресу (при выходе за 0x0..0xF бросает std::out_of_range)
		void write(Address, Word); 

// Cбросить всю память в 0
		void clear(); 

// Загрузка блока слов начиная с startAddr (при нехватке места бросает std::out_of_range)
		void load(const std::vector <Word>&, Address = 0); // загрузить всю память 

// Выгрузка диапазона ячеек [startAddr..endAddr] включительно в вектор
		std::vector <Word> save(Address = 0, Address = MEM_SIZE - 1) const; // сохранить всю память 

// Отладочный вывод всей памяти в консоль (формат: [ADDR] HEX DEC)
		void dump() const;
	};
} // namespace marc

