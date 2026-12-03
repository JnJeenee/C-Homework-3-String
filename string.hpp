#pragma once

#include <iostream>

class String{
public:
    String(const char* str);
    String(const size_t n, const char c);
    String(const String& other);
    String();
    size_t Length() const;
    size_t Capacity() const;
    size_t Size() const;
    void PushBack(char c);
    void PopBack();
    const char& Front() const;
    const char& Back() const;
    char& Front();
    char& Back();
    size_t Find(const String& substring) const;
    size_t Rfind(const String& substring) const;
    String Substr(size_t start, size_t count) const;
    bool Empty() const;
    void Clear();
    void ShrinkToFit();
    const char* Data() const;
    char* Data();
    String operator+(const String& other) const;
    String operator+(const char other) const;
    String& operator=(const String& other);
    bool operator==(const String& other) const;
    bool operator<(const String& other) const;
    bool operator>(const String& other) const;
    bool operator<=(const String& other) const;
    bool operator>=(const String& other) const;
    const char& operator[](const size_t index) const;
    char& operator[](const size_t index);
    String& operator+=(const String& other);
    String& operator+=(const char other);
    ~String();
private:
    size_t capacity = 0;
    size_t size = 0;
    char* data = nullptr;
};
String operator+(const char c, const String& other);
String operator+(const char* c, const String& other);
bool operator==(const char* a, const String& b);
bool operator<(const char* a, const String& b);
bool operator>(const char* a, const String& b);
bool operator<=(const char* a, const String& b);
bool operator>=(const char* a, const String& b);
std::ostream& operator<<(std::ostream& c, const String& str);
std::istream& operator>>(std::istream& c, String& str);