// Type 1 (Not singleton pattern)

#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Logger{
    static Logger * loggerInstance;
    static int ctr;
public:
    Logger();   // here we created the constructor as public to access it outside the class
    void Log(string msg);
};

int Logger::ctr = 0;
Logger * Logger::loggerInstance = nullptr;

Logger::Logger(){
    ctr++;
    cout<<"New instance created, current no. "<<ctr<<endl;
}


void Logger::Log(string msg){
    cout<<msg<<endl;
}


int main() {
    Logger * logger1 = new Logger();
    logger1->Log("User 1 logged");
    Logger * logger2 = new Logger();
    logger2->Log("User 2 logged");

    return 0;
}

// For this we get this output:

// New instance created, current no. 1
// User 1 logged
// New instance created, current no. 2
// User 2 logged

// ----------------------------------------------------------------------------------------------------------------------------------------------------------------


// Type 2 (Making it singleton):

#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Logger{
    static Logger * loggerInstance;
    static int ctr;
    Logger();   // we made constructor as private to prevent direct instantiation
public:
    static Logger * getLogger();
    void Log(string msg);
};

int Logger::ctr = 0;
Logger * Logger::loggerInstance = nullptr;

Logger::Logger(){
    ctr++;
    cout<<"New instance created, current no. "<<ctr<<endl;
}

// We changed it to this so that only one instance is created and other instances are not created
Logger * Logger::getLogger(){
    if(loggerInstance == nullptr){
        loggerInstance = new Logger();
    }
    return loggerInstance;
}

void Logger::Log(string msg){
    cout<<msg<<endl;
}


int main() {
    Logger * logger1 = Logger::getLogger();
    logger1->Log("User 1 logged");
    Logger * logger2 = Logger::getLogger();
    logger2->Log("User 2 logged");

    return 0;
}


// Output:

// New instance created, current no. 1
// User 1 logged
// User 2 logged


// ----------------------------------------------------------------------------------------------------------------------------------------------------------------


// Follow up question: what if multithreading system is used? and multiple threads are accessing the singleton class at once( meaning this condition: "if(loggerInstance == nullptr)" will be seen as true
// as 2 or more threads see this as first time) so if 2 threads access the singleton class at once time then 2 instances will be created so we need to make it thread safe.


// Online C++ compiler to run C++ program online
#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Logger{
    static Logger * loggerInstance;
    static int ctr;
    Logger();
public:
    static Logger * getLogger();
    void Log(string msg);
};

int Logger::ctr = 0;
Logger * Logger::loggerInstance = nullptr;

Logger::Logger(){
    ctr++;
    cout<<"New instance created, current no. "<<ctr<<endl;
}

Logger * Logger::getLogger(){
    if(loggerInstance == nullptr){
        loggerInstance = new Logger();
    }
    return loggerInstance;
}

void Logger::Log(string msg){
    cout<<msg<<endl;
}

void user1logs(){
    Logger * logger1 = Logger::getLogger();
    logger1->Log("User 1 logged");
}
void user2logs(){
    Logger * logger2 = Logger::getLogger();
    logger2->Log("User 2 logged");
}

int main() {
    thread t1(user1logs);
    thread t2(user2logs);
    t1.join();
    t2.join();

    return 0;
}

// Now this can give any output, for example:

// New instance created, current no. 2New instance created, current no. 2
// User 1 logged

// User 2 logged


// OR executing same command gave this output:

// New instance created, current no. 2
// User 1 logged
// New instance created, current no. 2
// User 2 logged



// so to overcome this we use mutex to make it thread safe.
// Now when one thread accesses the getLogger() function, 
// it locks the mutex from other threads so that other threads cannot access the getLogger() function until the first thread releases the mutex.


#include <iostream>
#include <bits/stdc++.h>
#include <mutex>
using namespace std;

class Logger{
    static Logger * loggerInstance;
    static int ctr;
    static mutex mtx;
    Logger();
public:
    static Logger * getLogger();
    void Log(string msg);
};

int Logger::ctr = 0;
Logger * Logger::loggerInstance = nullptr;
mutex Logger::mtx;

Logger::Logger(){
    ctr++;
    cout<<"New instance created, current no. "<<ctr<<endl;
}

Logger * Logger::getLogger(){
    mtx.lock(); // we locked the mutex so that only one thread can access the singleton class at a time
    if(loggerInstance == nullptr){
        loggerInstance = new Logger();
    }
    mtx.unlock(); // we unlocked the mutex so that other threads can access the singleton class
    return loggerInstance;
}

void Logger::Log(string msg){
    cout<<msg<<endl;
}

void user1logs(){
    Logger * logger1 = Logger::getLogger();
    logger1->Log("User 1 logged");
}
void user2logs(){
    Logger * logger2 = Logger::getLogger();
    logger2->Log("User 2 logged");
}

int main() {
    thread t1(user1logs);
    thread t2(user2logs);
    t1.join();
    t2.join();

    return 0;
}

// There is still one problem, mutex lock is very costly and we cant apply it everytime, even when loggerInstance isn't nullptr.
// so we use double check locking to overcome this problem.
// Double check locking is a technique used to improve the performance of the singleton pattern by reducing the number of times the mutex is locked.

// we replace this piece of code:

Logger * Logger::getLogger(){
    mtx.lock(); // we locked the mutex so that only one thread can access the singleton class at a time
    if(loggerInstance == nullptr){
        loggerInstance = new Logger();
    }
    mtx.unlock(); // we unlocked the mutex so that other threads can access the singleton class
    return loggerInstance;
}

// with this:

Logger * Logger::getLogger(){
    if(loggerInstance == nullptr){ // fast check to see if loggerInstance is nullptr
        mtx.lock(); // if loggerInstance is nullptr, we lock the mutex
        if(loggerInstance == nullptr){ // double check to see if loggerInstance is nullptr
            loggerInstance = new Logger(); // if loggerInstance is nullptr, we create a new Logger instance
        }
        mtx.unlock(); // we unlock the mutex
    }
    return loggerInstance; // we return the loggerInstance
}


// so this way we can avoid the overhead of mutex lock and unlock.



// A LITTLE ABOUT MUTEXES:

// ❌ “Mutex locks a class”
// ❌ “Mutex locks all functions of a class”

// ✅ Mutex is just an object
// ✅ Only threads locking the same mutex coordinate

// Same class ke mutex hi ek dusre ko block krte hai, meaning if we lock the mutex of a class, other threads of the same class cannot access the functions
// of the class until the mutex is unlocked and mutexes in other classes are not affected.
