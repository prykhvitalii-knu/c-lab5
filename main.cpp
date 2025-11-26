#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <future>     
#include <syncstream> 

using namespace std;

void slow(const string& name) {
    this_thread::sleep_for(chrono::seconds(7));
    osyncstream(cout) << name << " completed (7 sec)\n";
}

void quick(const string& name) {
    this_thread::sleep_for(chrono::seconds(1));
    osyncstream(cout) << name << " completed (1 sec)\n";
}

void work() {
    auto start = chrono::high_resolution_clock::now();

    promise<void> p_A1_done;
    shared_future<void> f_A1_done = p_A1_done.get_future();

    promise<void> p_A4_done;
    shared_future<void> f_A4_done = p_A4_done.get_future();

    auto t1 = async(launch::async, [f_A1_done]() {
        slow("A2");

        f_A1_done.wait(); 
        quick("B");

        quick("D");
    });

    auto t2 = async(launch::async, [f_A4_done]() {
        slow("A3"); 

        f_A4_done.wait();

        quick("C");
    });

    quick("A1");
    p_A1_done.set_value();  

    quick("A4");            
    p_A4_done.set_value();

    t1.get();
    t2.get();

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;

    cout << "Total time: " << elapsed.count() << " seconds." << endl;
    cout << "Work is done!" << endl;
}

int main() {
    work();
    return 0;
}