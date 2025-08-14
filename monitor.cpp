#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#include <iphlpapi.h>
#pragma comment(lib, "iphlpapi.lib")
#else
#include <fstream>
#include <sstream>
#endif

struct SystemStats
{
    double cpuUsage;
    double memoryUsage;
    double networkUsage;
};

#ifndef _WIN32
// Linux Functions
double getCPUUsageLinux()
{
    std::ifstream file("/proc/stat");
    std::string line;
    std::getline(file, line);
    std::istringstream ss(line);
    std::string cpu;
    double user, nice, system, idle;
    ss >> cpu >> user >> nice >> system >> idle;
    double total = user + nice + system + idle;
    return ((total - idle) / total) * 100.0;
}

double getMemoryUsageLinux()
{
    std::ifstream file("/proc/meminfo");
    std::string key;
    long totalMem, freeMem;
    file >> key >> totalMem >> key >> key >> freeMem;
    return ((totalMem - freeMem) / (double)totalMem) * 100.0;
}

double getNetworkUsageLinux()
{
    std::ifstream file("/proc/net/dev");
    std::string line;
    // skip headers
    std::getline(file, line);
    std::getline(file, line);
    long rx_bytes = 0, tx_bytes = 0;
    while (std::getline(file, line))
    {
        std::istringstream ss(line);
        std::string iface;
        long rcv, tmp, snd;
        ss >> iface >> rcv;
        rx_bytes += rcv;
    }
    return rx_bytes / 1024.0; // KB
}
#else
// Windows Functions
double getCPUUsageWindows()
{
    // Simplified placeholder - implement Windows CPU usage using PDH or GetSystemTimes
    return 15.0;
}

double getMemoryUsageWindows()
{
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(memInfo);
    GlobalMemoryStatusEx(&memInfo);
    return (double)(memInfo.ullTotalPhys - memInfo.ullAvailPhys) / memInfo.ullTotalPhys * 100.0;
}

double getNetworkUsageWindows()
{
    // Placeholder for network usage
    return 200.0;
}
#endif

int main()
{
    std::vector<SystemStats> history;
    int refreshInterval = 2; // seconds

    for (int i = 0; i < 5; ++i)
    { // Run 5 times for demo
#ifdef _WIN32
        double cpu = getCPUUsageWindows();
        double mem = getMemoryUsageWindows();
        double net = getNetworkUsageWindows();
#else
        double cpu = getCPUUsageLinux();
        double mem = getMemoryUsageLinux();
        double net = getNetworkUsageLinux();
#endif
        history.push_back({cpu, mem, net});
        std::cout << "CPU: " << cpu << "% | Memory: " << mem << "% | Net: " << net << " KB\n";
        std::this_thread::sleep_for(std::chrono::seconds(refreshInterval));
    }

    return 0;
}
