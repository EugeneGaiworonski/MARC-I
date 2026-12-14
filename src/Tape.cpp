/**
 * @file Tape.cpp
 * @brief Реализация методов внешнего запоминающего устройства на магнитной ленте вычислительной машины MARC-I.
 */

#include <iostream>
#include <cstdint>
#include <fstream>
#include <filesystem>
#include <array>
#include "Tape.hpp"

namespace marc {
  Tape::Tape(const std::filesystem::path& path) { 
    mount(path); 
  }
  
  bool Tape::mount(const std::filesystem::path& path) {
    unmount();
    std::error_code errCode;
    filePath = path;
// Проверяем существование и тип файла
    if (std::filesystem::is_regular_file(filePath, errCode) == false) {
      std::cerr << "BINARY FILE NOT FOUND: " << filePath << '\n';
      filePath = "";
      return false;
    }
// Проверяем размер файла
    if (std::filesystem::file_size(filePath, errCode) != TAPE_CAPACITY * sizeof(Word)) {
      std::cerr << "INVALID BINARY FILE SIZE: " << filePath << '\n';
      filePath.clear();
      return false;
    }
// Открываем двоичный файл для чтения и записи 
    tapeFile.open(filePath, std::ios::binary | std::ios::in | std::ios::out);
    if (tapeFile.is_open() == false) {
      std::cerr << "BINARY FILE NOT OPENED: " << filePath << '\n';
      filePath = "";
      return false;
    }
    status = DeviceStatus::dsREADY;
    tapePosition = 0;
    tapeFile.clear();
    return true;
  }
  
  void Tape::reset() {
    if (isMounted()) {
      tapePosition = 0;
      tapeFile.clear();
      tapeFile.seekg(0);
      tapeFile.seekp(0);
      status = DeviceStatus::dsREADY;
    }
  }

  void Tape::unmount() {
    if (tapeFile.is_open()) tapeFile.close();
    tapePosition = 0;
    filePath = "";
    status = DeviceStatus::dsERROR;
  }
  
  bool Tape::isMounted() const {
    return tapeFile.is_open();
  }

  bool Tape::read(Word& output) {
    if (isMounted() == false) return false;
    if (status == DeviceStatus::dsERROR) return false;
    if (tapePosition >= TAPE_CAPACITY) {
      status = DeviceStatus::dsERROR;
      return false;
    }
    tapeFile.clear();
    tapeFile.seekg(static_cast<std::streamoff>(tapePosition * sizeof(Word)));
    std::array<char, 2> rawBytes{};
    tapeFile.read(rawBytes.data(), 2);
    // Достигнут конец ленты ?
    if (tapeFile.gcount() != 2) {
      tapeFile.clear();
      status = DeviceStatus::dsERROR;
      return false;
    }
    uint16_t rawWord = (static_cast<uint16_t>(static_cast<uint8_t>(rawBytes[0])) << 8) | static_cast<uint8_t>(rawBytes[1]);
    output = toWord(rawWord);
    ++tapePosition;
    return true;
  }

  bool Tape::write(Word input) {
    if (isMounted() == false) return false;
    if (tapePosition >= TAPE_CAPACITY) {
      status = DeviceStatus::dsERROR;
      return false;
    }
    tapeFile.clear();
    tapeFile.seekp(static_cast<std::streamoff>(tapePosition * sizeof(Word)));
    std::array<char, 2> rawBytes{};
    uint16_t rawWord = toUnsigned(input);
    rawBytes[0] = static_cast<char>((rawWord >> 8) & 0xFF);
    rawBytes[1] = static_cast<char>(rawWord & 0xFF);
    tapeFile.write(rawBytes.data(), 2);
    // Конец ленты?
    if (tapeFile.fail()) {
      tapeFile.clear();
      status = DeviceStatus::dsERROR;
      return false;
    }
    ++tapePosition;
    status = DeviceStatus::dsREADY;
    return true;
  }

  bool Tape::control(Address command, Address addrA2, Word& memData) {
  
  }

} // namespace marc
