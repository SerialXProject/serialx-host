// Sottoinsieme delle API Arduino per compilare ed eseguire gli sketch su PC.
// È implementato solo ciò che serve a SerialX: non è un emulatore completo.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>

// =====================================================================
// Tipi e costanti
// =====================================================================
typedef uint8_t byte;

#define LED_BUILTIN 13

// Attenzione: INPUT collide con una struct di <windows.h>.
// Nei file che usano Win32, includere <windows.h> prima di questo header.
#define INPUT 0
#define OUTPUT 1

#define LOW 0
#define HIGH 1

// =====================================================================
// Memoria Flash (AVR)
// Su PC non esiste uno spazio di indirizzamento separato: queste macro
// si riducono alle normali stringhe e funzioni C.
// =====================================================================
#define PROGMEM
#define PSTR(s) (s)
#define F(s) (s)

#define strcmp_P(s1, s2) strcmp(s1, s2)
#define strncmp_P(s1, s2, n) strncmp(s1, s2, n)

// Solo forward declaration, per compatibilità con le firme Arduino.
class __FlashStringHelper;

// =====================================================================
// String
// Versione minimale di Arduino String, basata su std::string.
// =====================================================================
class String
{
private:
    std::string val;

public:
    String() : val("") {}
    String(const char *s) : val(s ? s : "") {} // nullptr -> stringa vuota
    String(const std::string &s) : val(s) {}
    String(int n) : val(std::to_string(n)) {}
    String(unsigned int n) : val(std::to_string(n)) {}
    String(long n) : val(std::to_string(n)) {}
    String(unsigned long n) : val(std::to_string(n)) {}

    // Il puntatore è valido finché la stringa non viene modificata.
    const char *c_str() const { return val.c_str(); }
    size_t length() const { return val.length(); }
    operator std::string() const { return val; }

    // Rimuove gli spazi iniziali e finali, in place.
    void trim();

    String &operator+=(char c)
    {
        val += c;
        return *this;
    }

    String &operator+=(const char *s)
    {
        val += s;
        return *this;
    }

    String &operator+=(const String &rhs)
    {
        val += rhs.val;
        return *this;
    }

    String operator+(char c) const { return String(val + c); }

    // Non membro, così accetta conversioni anche sul lato sinistro
    // (es. "abc" + str).
    friend String operator+(const String &lhs, const String &rhs)
    {
        return String(lhs.val + rhs.val);
    }
};

// =====================================================================
// Funzioni core
// =====================================================================
void pinMode(int pin, int mode);    // solo log
void digitalWrite(int pin, int val); // solo log
void delay(int ms);
long random(int min, int max);       // intervallo [min, max)

// =====================================================================
// Seriale
// Sostituto di HardwareSerial che usa una porta del PC.
// begin/end/available/read e la scrittura sono implementati in
// serial_port_win.cpp / serial_port_posix.cpp. L'handle è opaco per non
// esporre <windows.h> o <termios.h> in questo header.
// =====================================================================
class PC_HardwareSerial
{
private:
    void *portHandle;
    bool connected;

public:
    PC_HardwareSerial();
    ~PC_HardwareSerial();

    // La classe possiede l'handle: la copia è vietata.
    PC_HardwareSerial(const PC_HardwareSerial &) = delete;
    PC_HardwareSerial &operator=(const PC_HardwareSerial &) = delete;

    void begin(int baud);
    void end();
    explicit operator bool() const; // true se la porta è aperta

    // --- Lettura (timeout di 1 s per byte, come il default Arduino) ---
    int available();
    char read(); // chiamare solo se available() > 0
    size_t readBytesUntil(char terminator, char *buffer, size_t length); // senza '\0' finale
    String readStringUntil(char terminator);

    // --- print ---
    void print(char c);
    void print(const char *s);
    void print(const std::string &s);
    void print(const String &s);
    void print(const __FlashStringHelper *s) { print(reinterpret_cast<const char *>(s)); }
    void print(int n);
    void print(unsigned int n);
    void print(long n);
    void print(unsigned long n);
    void print(double f); // 2 decimali
    void print(double f, int digits);

    // --- println (terminatore CRLF) ---
    void println();
    void println(char c);
    void println(const char *s);
    void println(const std::string &s);
    void println(const String &s);
    void println(const __FlashStringHelper *s) { println(reinterpret_cast<const char *>(s)); }
    void println(int n);
    void println(unsigned int n);
    void println(long n);
    void println(unsigned long n);
    void println(double f);
    void println(double f, int digits);
};

extern PC_HardwareSerial Serial;