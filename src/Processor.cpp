/**
 * @file Processor.cpp
 * @brief Реализация цикла выборки-декодирования-исполнения центрального процессора MARC-I.
 */

#include "Processor.hpp"

namespace marc {
	Instruction Processor::decode(Word word) const {
		Instruction buffer{};
		uint16_t rawWord = toUnsigned(word);
		buffer.a1 = static_cast <Address> ((rawWord >> SHIFT_A1) & ADDRESS_MASK);
		buffer.a2 = static_cast <Address> ((rawWord >> SHIFT_A2) & ADDRESS_MASK);
		buffer.a3 = static_cast <Address> ((rawWord >> SHIFT_A3) & ADDRESS_MASK);
		buffer.opCode = static_cast <OpCode> ((rawWord >>SHIFT_OPCODE) & ADDRESS_MASK);
		return buffer;
	}

	void Processor::execute() {
		const int32_t op1 = static_cast<int32_t>(memory.read(CR.a1));
		const int32_t op2 = static_cast<int32_t>(memory.read(CR.a2));
		
		switch (CR.opCode) {
		case OpCode::opMOVE: {	// 0x0 NOOP / COPY (RAM[Addr3]=RAM[Addr1]) / CPYX (RAM[A3]=RAM[Addr1+RAM[Addr2]]) family 
			if ((CR.a1 == 0) && (CR.a2 == 0) && (CR.a3 == 0)) {
				// NOOP: пустая операция
			}
			else if (CR.a2 == 0) 
				// COPY: RAM[A3] = RAM[A1]
				memory.write(CR.a3, static_cast<Word>(op1));
			else { 
				// CPYX: RAM[A3] = RAM[A1 + RAM[A2]]
				const int32_t effAddr = static_cast<int32_t>(CR.a1) + op2; 
				if (effAddr <0 || effAddr > MAX_ADDRESS) {
					omega.e = true; // Не трогаем память и взводим e
					break;
				}
				memory.write(CR.a3, memory.read(static_cast<Address>(effAddr)));
			}
			break;
		}
		case OpCode::opIADD: {	// 0x1 IADD (RAM[Addr3] = RAM[Addr1] + RAM[Addr2])
			const int32_t result = op1 + op2;
			omega.update(result);
			memory.write(CR.a3, static_cast<Word>(result));
			break;
		}
		case OpCode::opIDIV: {	// 0x2 IDIV (RAM[Addr3] = RAM[Addr1] / RAM[Addr2])
			if (op2 == 0) {
				omega.e = true;
				break;
			}
			const int32_t result = op1 / op2;
			omega.update(result);
			memory.write(CR.a3, static_cast<Word>(result));
			break;
		}
		case OpCode::opISUB: {	// 0x3 ISUB (RAM[Addr3] = RAM[Addr1] - RAM[Addr2])
			const int32_t result = op1 - op2;
			omega.update(result);
			memory.write(CR.a3, static_cast<Word>(result));
			break;
		}
		case OpCode::opTR0: {		// 0x4 TR0  CP = Addr3, if (omega.z == true)
			if (omega.z == true) CP = CR.a3;
			break;
		}
		case OpCode::opIMUL: {	// 0x5 IMUL (RAM[Addr3] = RAM[Addr1] * RAM[Addr2])
			const int32_t result = op1 * op2;
			omega.update(result);
			memory.write(CR.a3, static_cast<Word>(result));
			break;
		}
		case OpCode::opTRPLUS: {// 0x6 TR+ CP = Addr3, if (omega.z == false && omega.s == false)
			if ((omega.z == false) && (omega.s == false)) CP = CR.a3;
			break;
		}
		case OpCode::opHALT: {	// 0x7 STOP / TROV (CP = Addr3 if omega.e == true) family
			if ((CR.a1 == 0) && (CR.a2 == 0) && (CR.a3 == 0)) 
				// 0x7 STOP
				halted = true;
			else if ((CR.a1 == 0) && (CR.a2 == 0) && (CR.a3 != 0)) { 
				// TROV (CP = Addr3 if omega.e == true)
				if (omega.e == true) {
					CP = static_cast<Address>(CR.a3);
					omega.e = false; // ! Сбрасываем флаг переполнения !
				}
			}
			break;
		}
		case OpCode::opJUMP: {	// 0x8 TR (CP = Addr3) / TRI (CP = RAM[Addr3]) family
			if ((CR.a2 == 1) && (CR.a1 == 0))
				// TRI(CP = RAM[Addr3])
				CP = static_cast<Address>(toAddress(memory.read(CR.a3)));
			else if ((CR.a2 == 0) && (CR.a1 == 0))
				// TR(CP = Addr3)
				CP = CR.a3;
			break;
		}
		case OpCode::opNOT: {		// 0x9 NOT (RAM[Addr3] = ~ RAM[Addr1])
			const Word result = static_cast<Word>(~op1);
			omega.update(result);
			memory.write(CR.a3, result);
			break;
		}
		case OpCode::opIMOD: {	// 0xA IMOD (RAM[Addr3] = RAM[Addr1] % RAM[Addr2])
			if (op2 == 0) {
				omega.e = true;
				break;
			}
			const int32_t result = op1 % op2;
			omega.update(result);
			memory.write(CR.a3, static_cast<Word>(result));
			break;
		}
		case OpCode::opAND: {		// 0xB AND (RAM[Addr3] = RAM[Addr1] & RAM[Addr2])
			const Word result = static_cast<Word>(op1 & op2);
			omega.update(result);
			memory.write(CR.a3, result);
			break;
		}
		case OpCode::opIOR: {		// 0xC IOR (RAM[Addr3] = RAM[Addr1] | RAM[Addr2])
			const Word result = static_cast<Word>(op1 | op2);
			omega.update(result);
			memory.write(CR.a3, result);
			break;
		}
		case OpCode::opREAD: {	// 0xD READ (for (i = 0; i < A2; i++) MEM[Addr1 + i] = DEV[Addr3])
			break;
		}
		case OpCode::opWRTE: {	// 0xE WRTE (for (i = 0; i < A2; i++) DEV[A3] = MEM[Addr1 + i])
			break;
		}
		case OpCode::opCTRL: {	// 0xF CTRL (MEM[Addr2] = DEV[Addr3].ctrl(Addr1))
			break;
		}
		}
	}

	Processor::Processor(Memory& mem) : memory(mem) {
		reset();
	}

	void Processor::start() {
		halted = false;
	}

	void Processor::reset() {
		CP = 0;
		CR.clear();
		omega.reset();
		halted = true;
	}

	bool Processor::step() {
		if (halted) return false;
		CR = decode(memory.read(CP));
		CP = (CP + 1) & ADDRESS_MASK; //Заворачиваем как во взрослых процессорах
		execute();
		return !halted;
	}

	Address Processor::getCP() const {
		return CP;
	}

	Omega Processor::getOmega() const {
		return omega;
	}

	bool Processor::isHalted() const {
		return halted;
	}
} // namespace marc