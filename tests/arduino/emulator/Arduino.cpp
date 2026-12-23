#include "Arduino.h"

#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <thread>

// Definita in serial_port_win.cpp / serial_port_posix.cpp.
void writeToPort(void *portHandle, bool connected, const char *s);

PC_HardwareSerial Serial;

namespace
{
    // Come Stream::timedRead() di Arduino: attende un byte fino a 1 s.
    // Restituisce false in caso di timeout.
    bool timedRead(PC_HardwareSerial &port, char &out)
    {
        using clock = std::chrono::steady_clock;
        const auto deadline = clock::now() + std::chrono::seconds(1);

        while (port.available() <= 0)
        {
            if (clock::now() >= deadline)
                return false;
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        out = port.read();
        return true;
    }
}

// =====================================================================
// Funzioni hardware
// =====================================================================

// Non c'è hardware reale: le operazioni sui pin vengono solo tracciate.
void pinMode(int pin, int mode)
{
    std::cout << "[PIN MODE] Pin " << pin << " impostato a "
              << (mode == OUTPUT ? "OUTPUT" : "INPUT") << std::endl;
}

void digitalWrite(int pin, int val)
{
    std::cout << "[DIGITAL WRITE] Pin " << pin << " impostato a " << val << std::endl;
}

void delay(int ms)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

// Intervallo [min, max), come in Arduino.
long random(int min, int max)
{
    return max <= min ? min : min + (std::rand() % (max - min));
}

// =====================================================================
// String
// =====================================================================

void String::trim()
{
    const char *whitespace = " \t\n\v\f\r"; // stesso set di isspace()

    const size_t start = val.find_first_not_of(whitespace);
    if (start == std::string::npos)
    {
        val.clear();
        return;
    }

    const size_t end = val.find_last_not_of(whitespace);
    val = val.substr(start, end - start + 1);
}

// =====================================================================
// PC_HardwareSerial
// begin/end/available/read sono nei file specifici per piattaforma.
// =====================================================================

PC_HardwareSerial::operator bool() const
{
    return connected;
}

// --- Lettura ---------------------------------------------------------

// Il terminatore viene consumato ma non incluso.
// Come su Arduino, il buffer NON viene terminato con '\0'.
size_t PC_HardwareSerial::readBytesUntil(char terminator, char *buffer, size_t length)
{
    size_t count = 0;
    char c;

    while (count < length && timedRead(*this, c) && c != terminator)
        buffer[count++] = c;

    return count;
}

String PC_HardwareSerial::readStringUntil(char terminator)
{
    String result;
    char c;

    while (timedRead(*this, c) && c != terminator)
        result += c;

    return result;
}

// --- print -----------------------------------------------------------

// Unico punto di uscita: tutti gli altri overload passano da qui.
void PC_HardwareSerial::print(const char *s)
{
    writeToPort(portHandle, connected, s);
}

void PC_HardwareSerial::print(char c) { print(std::string(1, c)); }
void PC_HardwareSerial::print(const std::string &s) { print(s.c_str()); }
void PC_HardwareSerial::print(const String &s) { print(s.c_str()); }
void PC_HardwareSerial::print(int n) { print(std::to_string(n)); }
void PC_HardwareSerial::print(unsigned int n) { print(std::to_string(n)); }
void PC_HardwareSerial::print(long n) { print(std::to_string(n)); }
void PC_HardwareSerial::print(unsigned long n) { print(std::to_string(n)); }
void PC_HardwareSerial::print(double f) { print(f, 2); } // default Arduino: 2 decimali

void PC_HardwareSerial::print(double f, int digits)
{
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(digits) << f;
    print(ss.str());
}

// --- println ---------------------------------------------------------

// CRLF, come Arduino.
void PC_HardwareSerial::println() { print("\r\n"); }

void PC_HardwareSerial::println(char c) { print(c); println(); }
void PC_HardwareSerial::println(const char *s) { print(s); println(); }
void PC_HardwareSerial::println(const std::string &s) { print(s); println(); }
void PC_HardwareSerial::println(const String &s) { print(s); println(); }
void PC_HardwareSerial::println(int n) { print(n); println(); }
void PC_HardwareSerial::println(unsigned int n) { print(n); println(); }
void PC_HardwareSerial::println(long n) { print(n); println(); }
void PC_HardwareSerial::println(unsigned long n) { print(n); println(); }
void PC_HardwareSerial::println(double f) { print(f); println(); }
void PC_HardwareSerial::println(double f, int digits) { print(f, digits); println(); }