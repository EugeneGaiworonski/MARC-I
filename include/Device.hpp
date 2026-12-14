/**
 * @file Device.hpp
 * @brief Абстрактный базовый интерфейс периферийных устройств MARC-I.
 */

#pragma once

#include "Types.hpp"
#include <cstddef>

namespace marc {
	constexpr std::size_t DEVICE_COUNT = 3;	// Общее количество периферийных устройств в системе

	// Идентификаторы устройств (поле A3 в командах READ, WRTE, CTRL)
	enum class DeviceId : Address {
		Tape = 0,
		Card = 1,
		Printer = 2
	};
	
	// Стандартные коды статуса устройств (возвращаются командой CTRL)
	enum class DeviceStatus : Word {
		dsREADY = 0,
		dsBUSY = 1, // Зарезервировано, не используется
		dsERROR = 2
	};

	class Device {
	protected:
		Device() = default;	// Защищаем конструктор: создавать можно только наследников 
	public:
		virtual ~Device() = default;	// Виртуальный деструктор обязателен
		// Запрещаем копирование интерфейсного класса
		Device(const Device&) = delete;
		Device& operator=(const Device&) = delete;
		// Базовые операции для команд READ (0xD), WRTE (0xE) и CTRL (0xF).
		// Возвращают true при успехе или false при отказе устройства (взводит omega.e = true)
		virtual void reset() = 0;
		virtual bool read(Word& output) = 0;
		virtual bool write(Word input) = 0;
		virtual bool control(Address command, Address addrA2, Word& data) = 0;
	};

} // namespace marc

