
#include "../string.hpp"
#include <algorithm>

String::String(const char* str){
    size_t i = 0;
    while(str[i] != '\0'){
        size++;
        i++;
    }
    data = new char[size + 1];
    std::copy(str, str + size, data);
    data[size] = '\0';
    capacity = size;
}

String::String(const size_t n, const char c){
    size = n;
    capacity = size;
    data = new char[size + 1];
    std::fill(data, data + size, c);
    data[size] = '\0';
}

String::String(const String& other){
    size = other.size;
    capacity = other.capacity;
    data = new char[capacity + 1];
    std::copy(other.data, other.data + size, data);
    data[size] = '\0';
}

String::String(){
    data = new char[1];
    data[0] = '\0';
}

size_t String::Length() const{
    return size;
}

size_t String::Capacity() const{
    return capacity;
}

size_t String::Size() const{
    return size;
}

void String::PushBack(char c){
    char* olddata = data;
    if(size >= capacity){
        capacity = (capacity == 0) ? 1 : capacity * 2;
        data = new char[capacity+1];
        std::copy(olddata, olddata + size, data);
        delete[] olddata;
    }
    data[size] = c;
    size++;
    data[size] = '\0';
}

void String::PopBack(){
    data[size-1] = '\0';
    size--;
}

char& String::Front(){
    return data[0];
}

char& String::Back(){
    return data[size - 1];
}

const char& String::Front() const{
    return data[0];
}

const char& String::Back() const{
    return data[size - 1];
}

size_t String::Find(const String& substring) const{
    for (size_t i = 0; i+substring.size <= size; i ++){
        size_t c = 0;
        for (size_t j = 0; j < substring.size; j++){
            if(data[i+j] == substring.data[j]){
                c++;
            }
            else{
                break;
            }
        }
        if (c == substring.size){
            return i;
        }
    }
    return size;
}

size_t String::Rfind(const String& substring) const {
    size_t res = size;
    for (size_t i = 0; i + substring.size <= size; i++) {
        size_t c = 0;
        for (size_t j = 0; j < substring.size; j++) {
            if (data[i+j] == substring.data[j]) {
                c++;
            }
            else {
                break;
            }
        }
        if (c == substring.size) {
            res = i;
        }
    }
    return res;
}

String String::Substr(size_t start, size_t count) const{
    if (start >= size){
        return String();
    }
    if (count > size - start) {
        count = size - start;
    }
    String substr(count, '\0');
    std::copy(data + start, data + start + count, substr.data);
    return substr;
}

bool String::Empty() const{
    if (size == 0){
        return true;
    }
    return false;
}

void String::Clear(){
    size = 0;
    data[0] = '\0';
}

void String::ShrinkToFit(){
    if (capacity != size){
        char* olddata = data;
        data = new char[size+1];
        std::copy(olddata, olddata + size, data);
        data[size] = '\0';
        delete[] olddata;
        capacity = size;
    }
}

const char* String::Data() const{
    return data;
}

char* String::Data(){
    return data;
}

String String::operator+(const String& other) const{
    String res(size+other.size, '\0');
    std::copy(data, data + size, res.data);
    std::copy(other.data, other.data + other.size, res.data + size);
    return res;
}

String String::operator+(const char other) const{
    String str(*this);
    str.PushBack(other);
    return str;
}

String operator+(const char* c, const String& other){
    String str(c);
    return str + other;
}

bool operator==(const char* a, const String& b){
    return String(a) == b;
}

bool operator<(const char* a, const String& b){
    return String(a) < b;
}

bool operator>(const char* a, const String& b){
    return String(a) > b;
}

bool operator<=(const char* a, const String& b){
    return String(a) <= b;
}

bool operator>=(const char* a, const String& b){
    return String(a) >= b;
}


String& String::operator=(const String& other){
    if (this == &other) {
        return *this;
    }
    else{
        if (capacity >= other.size){
            std::copy(other.data, other.data + other.size, data);
            data[other.size] = '\0';
            size = other.size;
        }
        else{
            char* str = new char[other.capacity+1];
            std::copy(other.data, other.data + other.size, str);
            str[other.size] = '\0';
            delete[] data;
            data = str;
            size = other.size;
            capacity = other.capacity;
        }
        return *this;
    }
}

bool String::operator==(const String& other) const{
    if (size != other.size){
        return false;
    }
    else{
        size_t c = 0;
        for (size_t i = 0; i < size; i++){
            if (data[i] == other.data[i]){
                c++;
            }
        }
        if (c == size){
            return true;
        }
        return false;
    }
}

bool String::operator<(const String& other) const{
    size_t msize = 0;
    bool res;
    if (size < other.size){
        msize = size;
        res = true;
    }
    else{
        msize = other.size;
        res = false;
    }
    for (size_t i = 0; i < msize; i++){
        if (data[i] == other.data[i]){
            continue;
        }
        else{
            if (data[i] < other.data[i]){
                return true;
            }
            else{
                return false;
            }
        }
    }
    return res;
}

bool String::operator>(const String& other) const{
    return other < *this;
}

bool String::operator<=(const String& other) const{
    return other > *this || other == *this;
}

bool String::operator>=(const String& other) const{
    return other < *this || other == *this;
}

const char& String::operator[](const size_t index) const{
    return data[index];
}
char& String::operator[](const size_t index){
    return data[index];
}

String& String::operator+=(const String& other){
    if(capacity >= size+other.size){
        std::copy(other.data, other.data + other.size, data + size);
        size = size + other.size;
        data[size] = '\0';
        return *this;
    }
    else{
        char* olddata = data;
        capacity = size + other.size;
        data = new char[capacity+1];
        std::copy(olddata, olddata + size, data);
        std::copy(other.data, other.data+other.size, data+size);
        delete[] olddata;
        size += other.size;
        data[size] = '\0';
        return *this;
    }
}

String& String::operator+=(const char other){
    PushBack(other);
    return *this;
}

String::~String(){
    delete[] data;
}

String operator+(const char c, const String& other){
    String ch(1, c);
    return ch + other; 
}

std::ostream& operator<<(std::ostream& c, const String& str){
    for(size_t i = 0; i < str.Size(); i++){
        c << str[i];
    }
    return c;
}

std::istream& operator>>(std::istream& c, String& str){
    str.Clear();
    char ch;
    while(c.get(ch)){
        if(ch == '\n'){
            break;
        }
        str.PushBack(ch);
    }
    return c;
}