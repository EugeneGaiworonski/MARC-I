# Карта архитектуры проекта: Mechano MARC-I

---

## Файл: `Types.hpp`
**Назначение:** Базовые типы данных эмулятора, константы и безопасные конвертеры между знаковым машинным словом и беззнаковыми типами/адресами.

### Типы и алиасы
* `using Address = uint16_t;` — 4-битный адрес ячейки памяти (диапазон `0x0`–`0xF`).
* `using Word = int16_t;` — основное 16-битное знаковое машинное слово.

### Свободные функции (Утилиты)
* `constexpr uint16_t toUnsigned(Word value)` — побитовое приведение знакового слова в беззнаковый `uint16_t` для безопасных сдвигов и масок.
* `constexpr Address toAddress(Word value)` — безопасно извлекает младшие 4 бита слова (`0x000F`), гарантируя валидный адрес от `0` до `15`.
* `constexpr Word toWord(uint16_t value)` — обратное приведение беззнакового 16-битного значения в машинное слово.

---

## Файл: `Memory.hpp` / `Memory.cpp`
**Назначение:** Сверхоперативная память MARC-I на 16 машинных слов (`0x0`–`0xF`).

### Константы
* `constexpr int MEM_SIZE = 16;` — фиксированный объём памяти в словах.

### Класс: `Memory`
* **Приватные поля:**
  * `std::array<Word, MEM_SIZE> mem;` — внутреннее хранилище ячеек памяти.
* **Публичные методы:**
  * `Memory()` — конструктор по умолчанию, инициализирует память нулями (через `clear()`).
  * `Word read(Address addr) const` — безопасное чтение слова по адресу (проверка границ через `.at()`).
  * `void write(Address addr, Word value)` — безопасная запись слова по адресу.
  * `void clear()` — обнуление всех ячеек памяти.
  * `void load(const std::vector<Word>& data, Address startAddr = 0)` — загрузка блока слов начиная с `startAddr` (при выходе за границы бросает `std::out_of_range`).
  * `std::vector<Word> save(Address startAddr, Address endAddr) const` — выгрузка диапазона ячеек `[startAddr..endAddr]` включительно в вектор (при неверном диапазоне бросает `std::out_of_range`).
  * `void dump() const` — отладочный вывод всей памяти в консоль в форматах `[ADDR] HEX DEC`.

---

## Файл: `Processor.hpp` / `Processor.cpp` *(интерфейс готов, реализация в работе)*
**Назначение:** Ядро центрального процессора MARC-I: декодер команд, АЛУ, регистр флагов `Omega` и управление тактами исполнения.

### Перечисления и структуры
* `enum class OpCode : Address` — 16 аппаратных кодов операций (`0x0`–`0xF`): `opMOVE`, `opIADD`, `opIDIV`, `opISUB`, `opTR0`, `opIMUL`, `opTRPLUS`, `opHALT`, `opJUMP`, `opNOT`, `opIMOD`, `opAND`, `opIOR`, `opREAD`, `opWRTE`, `opCTRL`.
* `struct Omega` — регистр признаков результата:
  * **Поля:** `bool z{false}`, `bool s{false}`, `bool e{false}`.
  * **Методы:** `constexpr void reset()`, `constexpr void update(int32_t value)` (ловит выход за `[INT16_MIN..INT16_MAX]` в триггер `e`, обновляет `z` и `s` по 16-битному результату).
* `struct Instruction` — декодированная инструкция (регистр команд `CR`):
  * **Поля:** `Address a1{0}`, `Address a2{0}`, `Address a3{0}`, `OpCode opCode{OpCode::opMOVE}`.
  * **Методы:** `constexpr void clear()`.

### Класс: `Processor`
* **Приватные поля:**
  * `Memory& memory;` — ссылка на оперативную память (внедрение зависимости через конструктор).
  * `Address CP;` — счётчик команд (4-битный адрес текущей инструкции).
  * `Instruction CR;` — регистр текущей декодированной инструкции.
  * `Omega omega;` — экземпляр регистра флагов статуса.
  * `bool halted;` — состояние останова (`true` после `reset()` или команды `STOP`).
* **Приватные методы:**
  * `Instruction decode(Word rawWord) const` — распаковка 16-битного слова в поля `CR`.
  * `void execute()` — исполнение инструкции из `CR`.
* **Публичные методы:**
  * `explicit Processor(Memory& mem)` — конструктор, связывающий CPU с памятью и выполняющий `reset()`.
  * `void reset()` — сброс `CP` в `0`, очистка `CR` и `omega`, перевод машины в состояние останова (`halted = true`).
  * `void start()` — снятие останова (`halted = false`) для запуска автоматического режима `RUN`.
  * `bool step()` — выполнение одного такта (*выборка -> инкремент CP -> декодирование -> исполнение*); возвращает `!halted`.
  * `Address getCP() const` — геттер счётчика команд.
  * `Omega getOmega() const` — геттер флагов `Omega`.
  * `bool isHalted() const` — проверка состояния останова.

---

## Следующие модули *(в планах)*
* `IDevice` / `MagneticTape` / `CardUnit` / `LinePrinter` — полиморфная иерархия периферийных устройств (`0`, `1`, `2`).
* `Computer` — фасад всей системы, объединяющий `Memory`, `Processor` и периферию.
* `Диагностические тесты в виде колод перфокарт (.DEC)`