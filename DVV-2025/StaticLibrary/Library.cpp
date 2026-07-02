#include <iostream>
#include <windows.h>
#include <cstring>
#include <cstdlib>
#include <cmath>

extern "C" {
    int __stdcall slength(char* buffer, char* str) {
        if (!str) return 0;
        return strlen(str);
    }
    int __stdcall atoii(char* buffer, char* ptr) {
        if (!ptr) return 0;
        return atoi(ptr);
    }
    int __stdcall outrad(char* ptr) {
        if (!ptr) std::cout << std::endl;
        else std::cout << ptr;
        return 0;
    }
    int __stdcall outlich(int value) {
        std::cout << value;
        return 0;
    }
    char* __stdcall copystr(char* buffer, char* str) {
        if (!buffer || !str) return nullptr;
        strcpy_s(buffer, 256, str);
        return buffer;
    }
    int __stdcall compare(char* buffer, char* a, char* b) {
        if (!a || !b) return 0;
        int res = strcmp(a, b);
        if (res < 0) return 0;
        if (res == 0) return 1;
        return 2;
    }
    char* __stdcall concat(char* buffer, char* str1, char* str2) {
        if (!buffer) return nullptr;
        buffer[0] = '\0';
        if (str1) strcat_s(buffer, 256, str1);
        if (str2) strcat_s(buffer, 256, str2);
        return buffer;
    }
    int __stdcall poww(int base, int exp) {
        return (int)std::pow(base, exp);
    }
}