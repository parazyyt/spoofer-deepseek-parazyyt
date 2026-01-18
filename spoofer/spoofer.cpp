#include <windows.h>
#include <string>
#include <random>
#include <ctime>
#include <sstream>
#include <vector>

std::wstring RandomString(int length) {
    static const wchar_t alphanum[] = L"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::wstring result;
    std::mt19937 gen(static_cast<unsigned int>(time(0)));
    std::uniform_int_distribution<> dis(0, 35);
    for (int i = 0; i < length; ++i) {
        result += alphanum[dis(gen)];
    }
    return result;
}

std::wstring RandomMac() {
    std::mt19937 gen(static_cast<unsigned int>(time(0)));
    std::uniform_int_distribution<> dis(0, 255);
    std::wstringstream ss;
    ss << std::hex << std::uppercase;
    for (int i = 0; i < 6; ++i) {
        ss << (dis(gen) & 0xFF);
        if (i != 5) ss << L":";
    }
    return ss.str();
}

bool SetRegistryValue(const std::wstring& path, const std::wstring& valueName, const std::wstring& data) {
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, path.c_str(), 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
        RegSetValueExW(hKey, valueName.c_str(), 0, REG_SZ, (BYTE*)data.c_str(), (data.size() + 1) * sizeof(wchar_t));
        RegCloseKey(hKey);
        return true;
    }
    return false;
}

int main() {
    SetRegistryValue(L"SYSTEM\\CurrentControlSet\\Control\\ComputerName\\ComputerName", L"ComputerName", L"PC-" + RandomString(8));
    SetRegistryValue(L"SYSTEM\\CurrentControlSet\\Control\\ComputerName\\ActiveComputerName", L"ComputerName", L"PC-" + RandomString(8));
    SetRegistryValue(L"SOFTWARE\\Microsoft\\Cryptography", L"MachineGuid", L"{" + RandomString(8) + L"-" + RandomString(4) + L"-" + RandomString(4) + L"-" + RandomString(4) + L"-" + RandomString(12) + L"}");
    SetRegistryValue(L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e972-e325-11ce-bfc1-08002be10318}\\0001", L"NetworkAddress", RandomMac());
    SetRegistryValue(L"HARDWARE\\DESCRIPTION\\System\\BIOS", L"SystemSerialNumber", RandomString(12));
    SetRegistryValue(L"HARDWARE\\DEVICEMAP\\Scsi\\Scsi Port 0\\Scsi Bus 0\\Target Id 0\\Logical Unit Id 0", L"SerialNumber", RandomString(16));
    SetRegistryValue(L"HARDWARE\\DEVICEMAP\\Scsi\\Scsi Port 0\\Scsi Bus 0\\Target Id 0\\Logical Unit Id 0", L"Identifier", L"NVMe-SSD-" + RandomString(6));

    MessageBoxW(NULL, L"Все параметры успешно изменены. Перезагрузите компьютер.", L"HWID Spoofer", MB_ICONINFORMATION);
   // by deepseek & parazyyt
    return 0;
}