/**
 * @file Memory.cpp
 * @brief Реализация методов оперативной памяти MARC-I.
 */

#include <stdexcept>
#include <iomanip>
#include <iostream>
#include "Memory.hpp"

namespace marc {

	Word Memory::read(Address addr) const {
		return mem.at(addr);	// .at() сам проверит границы [0..MEM_SIZE-1] и бросит std::out_of_range 
	}
	
	void Memory::write(Address addr, Word value) {
		mem.at(addr) = value;
	}

	void Memory::clear() {
		mem.fill(0);
	}

	void Memory::dump() const {
		const auto formatBackup = std::cout.flags();
		for (Address i = 0; i < MEM_SIZE; ++i) {
			const Word value = mem.at(i);
			std::cout << "\n[" << std::hex << std::uppercase << std::setfill('0') << std::setw(4) << i 
				<< "] " << std::setw(4) << toUnsigned(value) 
				<< " " << std::dec << std::showpos << std::setfill('0') << std::setw(6) << value << std::noshowpos;
		}
		std::cout << '\n';
		std::cout.flags(formatBackup);
	}

	void Memory::load(const std::vector <Word>& data, Address startAddr) {
		if (startAddr > MEM_SIZE || data.size() > MEM_SIZE - startAddr) throw std::out_of_range("ADDRESS OUT OF RANGE ON LOAD");
		for (size_t i = 0; i < data.size(); ++i) mem.at(i + startAddr) = data.at(i);
	}

	std::vector <Word> Memory::save(Address startAddr, Address endAddr) const {
		std::vector <Word> buffer;

		if (startAddr > endAddr || endAddr >= MEM_SIZE) throw std::out_of_range("ADDRESS OUT OF RANGE ON SAVE");
		for (size_t i = startAddr; i <= endAddr; i++) buffer.push_back(mem.at(i));
		return buffer;
	}

} // namespace marc