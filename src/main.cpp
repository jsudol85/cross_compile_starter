#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    std::cout << "Hello from Windows build! _WIN32 is defined.\n";
#else
    std::cout << "Hello, not a Windows build.\n";
#endif
    return 0;
}

