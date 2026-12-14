/**
 * @file Processor.hpp
 * @brief Центральный процессор MARC-I: декодер команд, регистры и управление тактами.
 */

#pragma once

#include <cstdint>
#include "Types.hpp"
#include "Memory.hpp"

namespace marc {
// Регистр признаков результата операции (Омега / W-регистр)	
	struct Omega {
		bool z{ false };	// Zero: результат последней операции равен 0
		bool s{ false };	// Sign: результат меньше 0 (знаковый бит равен 1)
		bool e{ false };	// Error: переполнение 16 бит, деление на 0 или отказ устройства

// Сброс всех флагов (завести команду? да-нет-не знаю - потом)
		constexpr void reset() {
			z = false; s = false; e = false;
		}

// Обновление флагов по 32-битному промежуточному результату АЛУ
// Корректно отрабатывает -32768 / -1 = +32768 (не влезает в int16_t)		
// При переполнении флаг "липкий", сбрасывается только через TROV или reset)
		constexpr void update(int32_t value) {
			if ((value > INT16_MAX) || (value < INT16_MIN)) e = true;
			if (static_cast <Word>(value) == 0) z = true; else z = false;
			if (static_cast <Word>(value) < 0) s = true; else s = false;
		}
	};

// Аппаратные коды операций (младшая тетрада машинного слова)
	enum class OpCode : Address {
		opMOVE = 0,		// NOOP / COPY / CPYX
		opIADD = 1,		// Знаковое сложение
		opIDIV = 2,		// Целочисленное знаковое деление
		opISUB = 3,		// Знаковое вычитание
		opTR0 = 4,		// Переход при z == 1
		opIMUL = 5,		// Знаковое умножение
		opTRPLUS = 6,	// Переход при z == 0 и s == 0 (> 0)
		opHALT = 7,		// STOP / TROV
		opJUMP = 8,		// Безусловные переходы TR / TRI
		opNOT = 9,		// Побитовая инверсия
		opIMOD = 0xA,	// Остаток от деления
		opAND = 0xB,	// Побитовое И
		opIOR = 0xC,	// Побитовое ИЛИ
		opREAD = 0xD,	// Ввод массива с устройства
		opWRTE = 0xE, // Вывод массива на устройство
		opCTRL = 0xF	// Управление устройством
	};

// Декодированная инструкция(регистр команд CR)
	struct Instruction {
		Address a1{ 0 };
		Address a2{ 0 };
		Address a3{ 0 };
		OpCode opCode{ OpCode::opMOVE };
		constexpr void clear() {
			a1 = 0;
			a2 = 0;
			a3 = 0;
			opCode = OpCode::opMOVE;
		}
	};

	class Processor {
	private:
		Memory& memory;	// Ссылка на оперативную память ОЗУ
		Address CP{};			// Счётчик команд (Command Pointer, адреса 0x0..0xF)
		Instruction CR{};	// Регистр текущей команды (Command Register)
		Omega omega{};		// Регистр флагов
		bool halted{ true };		// Флаг останова (true после запуска/сброса или команды STOP)

		Instruction decode(Word) const;
		void execute();

	public:
		explicit Processor(Memory& mem);	
		void start();						// Снятие останова (перевод в режим RUN)		
		void reset();						// Аппаратный сброс процессора в начальное состояние
		bool step();						// Выполнение одного такта (возвращает false, если машина остановлена)
		Address getCP() const;	// Текущее значение счётчика команд - только для отладки!
		Omega getOmega() const;	// Текущее состояние флагов Omega - только для отладки!
		bool isHalted() const;	// Проверка, остановлен ли процессор - только для отладки!
	};
} // namespace marc