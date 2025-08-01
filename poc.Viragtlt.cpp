
#include <windows.h>
#include <iostream>
#include <string>

/**
 * @brief A program to interact with the 'Viragtlt' kernel driver.
 * It sends a specific IOCTL command (0x82730030) to instruct the driver
 * to search for and terminate a process by its image name (passed via command line).
 */
int main(int argc, char* argv[]) {
    std::cout << "Viragtlt Driver Interaction Tool" << std::endl;
    std::cout << "--------------------------------" << std::endl;

    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <ProcessName.exe>" << std::endl;
        return -1;
    }

    std::string processName = argv[1];

    // The symbolic link for the device, accessible from user mode.
    const wchar_t* devicePath = L"\\\\.\\Viragtlt";

    // Open a handle to the device driver.
    std::wcout << L"Attempting to open device: " << devicePath << std::endl;
    HANDLE hDevice = CreateFileW(
        devicePath,
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        0,
        NULL
    );

    if (hDevice == INVALID_HANDLE_VALUE) {
        DWORD error = GetLastError();
        std::cerr << "Error: Failed to open the device. LastError = " << error << std::endl;
        if (error == 5)
            std::cerr << "Access denied. Run as Administrator." << std::endl;
        else if (error == 2)
            std::cerr << "Device not found. Check the device name or driver status." << std::endl;
        return -1;
    }

    std::cout << "Success: Device opened successfully." << std::endl;
    std::cout << "Sending command to terminate process: " << processName << std::endl;

    DWORD bytesReturned = 0;
    BOOL success = DeviceIoControl(
        hDevice,
        0x82730030,                         // IOCTL code
        (LPVOID)processName.c_str(),        // Input buffer: process name
        (DWORD)processName.length() + 1,    // Include null terminator
        NULL, 0,
        &bytesReturned,
        NULL
    );

    if (success) {
        std::cout << "Command executed successfully." << std::endl;
        std::cout << "Number of processes matched and attempted to terminate: " << bytesReturned << std::endl;
    }
    else {
        DWORD error = GetLastError();
        std::cerr << "Error: DeviceIoControl failed. LastError = " << error << std::endl;
    }

    CloseHandle(hDevice);
    std::cout << "Device handle closed." << std::endl;
    return 0;
}
