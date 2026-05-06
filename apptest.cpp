#define _WIN32_WINNT 0x0600
#include  <iostream>
#include  <cstring>
#include  <string>
#include  <map>
#include  <vector>
#include <io.h>
#include <stdio.h>
#include <cstdlib>
#include <algorithm>
#include <memory>
#include <stdarg.h>
#include  <chrono>
#include <mutex>
#include <queue>
#include <functional>
#include <fstream>
#include <sstream>
#include <Windows.h>
using namespace std;
class SafeQueue  {

 
       private  :
       std::queue<std::string> queue_ ;
       CRITICAL_SECTION cs_ ;
       // CONDITION_VARIABLE cv_ ;
       public  :
       SafeQueue() {
           InitializeCriticalSection(&cs_);
           // InitializeConditionVariable(&cv_);
       }
         ~SafeQueue() {
              DeleteCriticalSection(&cs_);
        }
        void  push ( const std::string& value) {
            EnterCriticalSection(&cs_);
            queue_.push(value);
            LeaveCriticalSection(&cs_);
            // WakeConditionVariable(&cv_);
        }
        std::string pop() {
            EnterCriticalSection(&cs_);
            while (queue_.empty()) {
                LeaveCriticalSection(&cs_);
                Sleep(100);
                EnterCriticalSection(&cs_);
                // SleepConditionVariableCS(&cv_, &cs_, INFINITE);
            }
            std::string value = queue_.front();
            queue_.pop();
            LeaveCriticalSection(&cs_);
            return value;
        }

};
class Logger {
private:
    static Logger* instance;
    std::ofstream file;

    Logger() {
        file.open("log.txt", std::ios::app);
    }

public:
    static Logger* getInstance() {
        if (!instance)
            instance = new Logger();
        return instance;
    }

    void log(const std::string& msg) {
        file << msg << std::endl;
        std::cout << "[LOG] " << msg << std::endl;
    }
};

Logger* Logger::instance = NULL;

class ILogger  {
    public :
    virtual  void write (const std::string &msg) = 0 ;
    virtual  ~ILogger() {}
};
class FileLogger : public ILogger {
public:
    void write(const std::string& msg) {
        Logger::getInstance()->log("FILE: " + msg);
    }
};

class ConsoleLogger : public ILogger {
public:
    void write(const std::string& msg) {
        std::cout << "[CONSOLE] " << msg << std::endl;
    }
};

class LoggerFactory {
    public :
    static std::unique_ptr<ILogger> createLogger(const std::string& type) {
        if (type == "file") {
            return std::unique_ptr<ILogger>(new FileLogger());
        } else if (type == "console") {
            return std::unique_ptr<ILogger>(new ConsoleLogger());
        }
        return std::unique_ptr<ILogger>();
    }
 
     
};

class AppSingeleton {



      private  :
      bool lance;
      std::string username ;
      std::string email ;
      std::string password ;
      std::vector<std::string > tasks  ;
      public :


};


struct Contact {
    string name;
    string phone;
};

class ContactManager {
private:
    vector<Contact> contacts;

public:
    void addContact(string name, string phone) {
        contacts.push_back(Contact{name, phone});
        Logger::getInstance()->log("Contact added: " + name);
    }

    void showContacts() {
        for (std::vector<Contact>::const_iterator it = contacts.begin(); it != contacts.end(); ++it) {
            cout << it->name << " - " << it->phone << endl;
        }
    }
};

//////////////////////////////////////////////////////////
// 🔷 File Manager
//////////////////////////////////////////////////////////

class FileManager {
public:
    static void saveContacts(const vector<Contact>& contacts) {
        ofstream file("contacts.txt");

        for (std::vector<Contact>::const_iterator it = contacts.begin(); it != contacts.end(); ++it) {
            file << it->name << "," << it->phone << endl;
        }
    }
};

//////////////////////////////////////////////////////////
// 🔷 Global Queue
//////////////////////////////////////////////////////////

SafeQueue queueMsg;

//////////////////////////////////////////////////////////
// 🔷 Producer Thread
//////////////////////////////////////////////////////////

DWORD WINAPI Producer(LPVOID lpParam) {
    for (int i = 0; i < 5; i++) {
        std::stringstream ss;
        ss << i;
        std::string msg = "Message " + ss.str();
        queueMsg.push(msg);

        Logger::getInstance()->log("Produced: " + msg);
        Sleep(500);
    }
    return 0;
}

//////////////////////////////////////////////////////////
// 🔷 Consumer Thread
//////////////////////////////////////////////////////////

DWORD WINAPI Consumer(LPVOID lpParam) {
    for (int i = 0; i < 5; i++) {
        string msg = queueMsg.pop();

        Logger::getInstance()->log("Consumed: " + msg);
    }
    return 0;
}

//////////////////////////////////////////////////////////
// 🔷 MAIN
//////////////////////////////////////////////////////////

int main() {

    // 🔷 Factory usage
    std::unique_ptr<ILogger> logger = LoggerFactory::createLogger("file");
    logger->write("System started");

    // 🔷 Contact Manager
    ContactManager cm;
    cm.addContact("ayoubo", "123456");
    cm.addContact("daddoo", "987654");

    cm.showContacts();

    // 🔷 Threads (CreateThread)
    HANDLE hProducer = CreateThread(NULL, 0, Producer, NULL, 0, NULL);
    HANDLE hConsumer = CreateThread(NULL, 0, Consumer, NULL, 0, NULL);

    WaitForSingleObject(hProducer, INFINITE);
    WaitForSingleObject(hConsumer, INFINITE);

    logger->write("System finished");



    return 0;
}