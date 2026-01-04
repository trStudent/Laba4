#include <iostream>
#include <string>
#include <vector>
#include <core/General/Process.h>
#include <core/General/File.h>
#include <core/General/Mutex.h>
#include <core/General/Semaphore.h>

using namespace core::General;

struct QueueHeader {
    int head;
    int tail;
    int max_records;
};

struct Message {
    char data[20];
};

int main() {
    std::string fileName;
    int maxRecords, senderCount;

    std::cout << "--- Receiver Process ---\n";
    std::cout << "Enter binary file name: "; std::cin >> fileName;
    std::cout << "Enter maximum number of records: "; std::cin >> maxRecords;

    File file = File::open(fileName.c_str(), GENERIC_READ | GENERIC_WRITE, 
                           FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, 
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    
    if (!file) {
        std::cerr << "Failed to create file.\n";
        return 1;
    }

    QueueHeader header = { 0, 0, maxRecords };
    file.write(reinterpret_cast<char*>(&header), sizeof(header));
    
    Message emptyMsg = { 0 };
    for (int i = 0; i < maxRecords; ++i) {
        file.write(emptyMsg.data, 20);
    }

    auto semEmpty = Semaphore::create(maxRecords, maxRecords, L"Local\\SemEmpty_" + utf8_to_wstring(fileName));

    auto semFull = Semaphore::create(0, maxRecords, L"Local\\SemFull_" + utf8_to_wstring(fileName));

    auto mutex = Mutex::create(L"Local\\Mutex_" + utf8_to_wstring(fileName));

    auto semReady = Semaphore::create(0, 100, L"Local\\SemReady_" + utf8_to_wstring(fileName));

    std::cout << "Enter number of sender processes: "; std::cin >> senderCount;
    std::vector<Process> senders;
    STARTUPINFOW si = { sizeof(si) };

    for (int i = 0; i < senderCount; ++i) {
        std::string cmdLine = "Sender.exe " + fileName;
        auto p = Process::create_utf8("", cmdLine, nullptr, nullptr, false, CREATE_NEW_CONSOLE, nullptr, "", si);
        if (p) senders.push_back(std::move(p));
    }

    std::cout << "Waiting for senders to be ready...\n";
    for (int i = 0; i < senderCount; ++i) {
        semReady.wait();
    }

    int choice = 0;
    while (true) {
        std::cout << "\n1. Read message\n2. Exit\nChoice: ";
        std::cin >> choice;

        if (choice == 2) break;

        std::cout << "Waiting for message (if queue is empty)..." << std::endl;
        semFull.wait();
        mutex.wait();

        file.setFilePointer(0);
        file.read(reinterpret_cast<char*>(&header), sizeof(header));

        Message msg;
        DWORD offset = sizeof(QueueHeader) + (header.head * sizeof(Message));
        file.setFilePointer(offset);
        file.read(msg.data, 20);

        std::cout << ">> Received: " << msg.data << std::endl;

        header.head = (header.head + 1) % header.max_records;
        file.setFilePointer(0);
        file.write(reinterpret_cast<char*>(&header), sizeof(header));

        mutex.release();
        semEmpty.release();
    }

    return 0;
}