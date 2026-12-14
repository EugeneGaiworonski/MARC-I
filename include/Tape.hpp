/**
 * @file Tape.hpp
 * @brief Реализация внешнего запоминающего устройства на магнитной ленте вычислительной машины MARC-I.
 */

#pragma once

#include "Device.hpp"
#include <fstream>
#include <filesystem>
#include <cstddef>

namespace marc {
	
	constexpr std::size_t TAPE_CAPACITY = 512;
		
	enum class TapeCommands : Address {
		cmREWIND = 1,
		cmSKIP = 	2,
		cmBACK = 3,
		cmSTAT =  0xF
	};
	
	class Tape final : public Device {
	private: 
		std::fstream tapeFile;
		std::filesystem::path filePath{};
		DeviceStatus status{ DeviceStatus::dsERROR };
		std::size_t tapePosition{};
	public:
		Tape() = default;
		explicit Tape(const std::filesystem::path& path);
		bool mount(const std::filesystem::path& path);
		void unmount();
		bool isMounted() const;
		void reset() override;
		bool read(Word& output) override;
		bool write(Word input) override;
		bool control(const Address command, Address addrA2, Word& memData) override;
	};
} // namespace marc 


