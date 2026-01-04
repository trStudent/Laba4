
#include <iostream>
#include <string>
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

int main(int argc, char* argv[]) {
    if (argc < 2) return 1;
    std::string fileName = argv[1];

    std::cout << "--- Sender Process ---\n";

    File file = File::open(fileName.c_str(), GENERIC_READ | GENERIC_WRITE, 
                           FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, 
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);

    auto semEmpty = Semaphore::open(L"Local\\SemEmpty_" + utf8_to_wstring(fileName));
    auto semFull = Semaphore::open(L"Local\\SemFull_" + utf8_to_wstring(fileName));
    auto mutex = Mutex::open(L"Local\\Mutex_" + utf8_to_wstring(fileName));
    auto semReady = Semaphore::open(L"Local\\SemReady_" + utf8_to_wstring(fileName));

    semReady.release();

    int choice = 0;
    while (true) {
        std::cout << "\n1. Send message\n2. Exit\nChoice: ";
        std::cin >> choice;

        if (choice == 2) break;

        std::cout << "Enter message (max 19 chars): ";
        std::string input;
        std::cin >> input;

        Message msg = { 0 };
        strncpy(msg.data, input.c_str(), 19);

        std::cout << "Waiting for free space (if queue is full)..." << std::endl;
        semEmpty.wait();
        mutex.wait();

        QueueHeader header;
        file.setFilePointer(0);
        file.read(reinterpret_cast<char*>(&header), sizeof(header));

        DWORD offset = sizeof(QueueHeader) + (header.tail * sizeof(Message));
        file.setFilePointer(offset);
        file.write(msg.data, 20);

        header.tail = (header.tail + 1) % header.max_records;
        file.setFilePointer(0);
        file.write(reinterpret_cast<char*>(&header), sizeof(header));

        mutex.release();
        semFull.release();
    }

    return 0;
}