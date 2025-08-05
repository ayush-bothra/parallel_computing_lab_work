#include <iostream>
#include <omp.h>
using namespace std;

void PCproblem(int threads, int bufsize)
{
    int l = 0; // shared data
    int x = 0; // mutex (Binary semaphore)

    double start = omp_get_wtime();
    omp_set_num_threads(threads);
    #pragma omp parallel shared(l)
    {
        if (omp_get_thread_num() == 0) {
            #pragma omp critical
            {
                cout<<"Master thread with Thread ID: "<<omp_get_thread_num()<<endl;
                cout<<"Since it is producer thread it is adding some data to be consumed by other consumer threads"<<endl;
                l = bufsize;
                x = 1;
                cout<<endl;
            }
        }
        else {
            while (x == 0) {
                // Wait for buffer to be filled
            }
            #pragma omp critical
            {
                cout<<"Waiting for buffer to be filled. Thread ID: "<<omp_get_thread_num()<<endl;
                if (l > 0) {
                    cout<<"Data is consumed by consumer with thread ID: "<<omp_get_thread_num()<<endl;
                    l -= 1;
                    cout<<"Remaining data: "<<l<<endl;
                }
                else {
                    cout<<"Did not find any data for thread ID: "<<omp_get_thread_num()<<endl;
                }
                cout<<endl;
            }
        }
    }
    
    double end = omp_get_wtime();
    cout << "Elapsed time: " << (end - start) * 1000 << " ms" << endl;
}

int main() {
    cout << "For 10 threads, 100 bufsize: \n";
    PCproblem(10,100);
    cout << "For 50 threads, 100 bufsize: \n";
    PCproblem(50,100);
    cout << "For 100 threads, 100 bufsize: \n";
    PCproblem(100,100);
    return 0;
}