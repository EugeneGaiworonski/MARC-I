/**
 * @file Types.hpp
 * @brief Базовые машинные типы, архитектурные константы и конвертеры MARC-I.
 */

#pragma once

#include <cstddef>	// для std::size_t
#include <cstdint>	// для uint16_t и int16_t

namespace marc {
	using Address = uint16_t;	// 4-битный адрес ячейки (от 0x0 до 0xF)
	using Word = int16_t;			// 16-битное знаковое машинное слово (-32768..32767)

	constexpr std::size_t MEM_SIZE = 16;																// Размер памяти 16 слов Word
	constexpr Address MAX_ADDRESS = static_cast<Address>(MEM_SIZE - 1);	// Максимальный адрес 0xF
	constexpr Address ADDRESS_MASK = 0x000F;														// Маска 0b0000'0000'0000'1111 для отсечения лишних бит 

// Формат машинной команды: [ A1 (4 бита) . A2 (4 бита) . A3 (4 бита) . OPCODE (4 бита) ]
	constexpr unsigned SHIFT_A1 = 12;			// Биты 15..12 — первый операнд
	constexpr unsigned SHIFT_A2 = 8;			// Биты 11..8  — второй операнд
	constexpr unsigned SHIFT_A3 = 4;			// Биты 7..4   — результат или адрес перехода
	constexpr unsigned SHIFT_OPCODE = 0;	// Биты 3..0   — код операции

// Перевод знакового слова в беззнаковое (нужно перед побитовыми сдвигами,
// чтобы избежать проблем со знаковым битом) 
	constexpr uint16_t toUnsigned(Word value) {
		return static_cast <uint16_t> (value);
	}

// Извлечение корректного адреса (0..F) из любого машинного слова
// (отбрасывает старшие 12 бит, гарантируя попадание в пределы ОЗУ)
	constexpr Address toAddress(Word value) {
		return static_cast <Address> (toUnsigned(value) & ADDRESS_MASK);
	}

// Обратная упаковка беззнакового 16-битного числа в машинное слово
	constexpr Word toWord(uint16_t value) {
		return static_cast <Word> (value);
	}
} // namespace marc