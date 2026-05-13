#include <iostream>
#include <bitset>
#include <string>
#include <sstream>

using namespace std;

struct IPAddress {
    unsigned char octet1, octet2, octet3, octet4;
};

unsigned int ipToUint(const IPAddress& ip) {
    return (static_cast<unsigned int>(ip.octet1) << 24) |
           (static_cast<unsigned int>(ip.octet2) << 16) |
           (static_cast<unsigned int>(ip.octet3) << 8)  |
           static_cast<unsigned int>(ip.octet4);
}

IPAddress uintToIp(unsigned int value) {
    IPAddress ip;
    ip.octet1 = (value >> 24) & 0xFF;
    ip.octet2 = (value >> 16) & 0xFF;
    ip.octet3 = (value >> 8)  & 0xFF;
    ip.octet4 = value & 0xFF;
    return ip;
}

void printIpDecimal(const IPAddress& ip) {
    cout << static_cast<int>(ip.octet1) << "."
         << static_cast<int>(ip.octet2) << "."
         << static_cast<int>(ip.octet3) << "."
         << static_cast<int>(ip.octet4);
}

void printIpBinary(const IPAddress& ip) {
    cout << bitset<8>(ip.octet1) << "."
         << bitset<8>(ip.octet2) << "."
         << bitset<8>(ip.octet3) << "."
         << bitset<8>(ip.octet4);
}

IPAddress parseIp(const string& ipStr) {
    IPAddress ip;
    char dot;
    stringstream ss(ipStr);
    int o1, o2, o3, o4;
    ss >> o1 >> dot >> o2 >> dot >> o3 >> dot >> o4;
    ip.octet1 = static_cast<unsigned char>(o1);
    ip.octet2 = static_cast<unsigned char>(o2);
    ip.octet3 = static_cast<unsigned char>(o3);
    ip.octet4 = static_cast<unsigned char>(o4);
    return ip;
}

int main() {
    string aStr = "192.168.3.1";
    string bStr = "172.16.33.3";
    string cStr = "255.255.255.0";

    IPAddress ipA = parseIp(aStr);
    IPAddress ipB = parseIp(bStr);
    IPAddress ipC = parseIp(cStr);

    cout << "Лабораторная работа №1" << endl;
    cout << "Вариант 3" << endl;
    cout << "-------------------------------" << endl;

    cout << "1. Число A (IPv4): ";
    printIpDecimal(ipA);
    cout << " в двоичной системе: ";
    printIpBinary(ipA);
    cout << endl;

    cout << "2. Число B (IPv4): ";
    printIpDecimal(ipB);
    cout << " в двоичной системе: ";
    printIpBinary(ipB);
    cout << endl;

    cout << "3. Число C (маска): ";
    printIpDecimal(ipC);
    cout << " в двоичной системе: ";
    printIpBinary(ipC);
    cout << endl;

    unsigned int uintA = ipToUint(ipA);
    unsigned int uintB = ipToUint(ipB);
    unsigned int uintC = ipToUint(ipC);

    unsigned int resultA = uintA & uintC;
    IPAddress ipResultA = uintToIp(resultA);

    unsigned int resultB = uintB & uintC;
    IPAddress ipResultB = uintToIp(resultB);

    cout << "4. Результат поразрядного умножения A & C: ";
    printIpDecimal(ipResultA);
    cout << " (";
    printIpBinary(ipResultA);
    cout << ")" << endl;

    cout << "   Результат поразрядного умножения B & C: ";
    printIpDecimal(ipResultB);
    cout << " (";
    printIpBinary(ipResultB);
    cout << ")" << endl;

    bool areEqual = (resultA == resultB);
    cout << "5. Сравнение результатов (A*C == B*C): ";
    if (areEqual) {
        cout << "True" << endl;
    } else {
        cout << "False" << endl;
    }

    cout << "-------------------------------" << endl;
    cout << "Комментарии:" << endl;
    cout << "- Преобразование в двоичную систему выполнено для каждого октета отдельно." << endl;
    cout << "- Поразрядное умножение (логическое И) применяется ко всем 32 битам адресов." << endl;
    cout << "- Результат A*C дает сеть, в которой находится узел A (192.168.3.0)." << endl;
    cout << "- Результат B*C дает сеть, в которой находится узел B (172.16.33.0)." << endl;
    cout << "- Эти сети различны, поэтому сравнение дало False." << endl;

    return 0;
}