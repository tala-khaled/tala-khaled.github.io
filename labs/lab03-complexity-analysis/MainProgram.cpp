// =====================================================================
// LAB 3 — Complexity Analysis
// ✍️ This is the ONLY file you edit. Replace every TODO below.
// The stubs compile, so you can submit (and get partial credit) after
// finishing each question.
// =====================================================================
#include "functions.hpp"

#include <chrono>
#include <cmath>
#include <string>

// ---------------- Q1: O(n^3) brute force ----------------
long long maxSubarrayCubic(const int arr[], int n, long long& steps) {
    long long best = arr[0];
    for(int i=0;i<n;i++)
        for(int j=i;j<n;j++){
            long long sum=0;
            for(int k=i; k<=j;k++){
                sum+=arr[k];
                steps++;
               }
            if (sum>best)best=sum;
           } 
    return best;
}

// ---------------- Q2: O(n^2) running sum ----------------
long long maxSubarrayQuadratic(const int arr[], int n, long long& steps) {
    long long best = arr[0];
    for (int i=0;i<n;i++){
         long long sum=0;
        for(int j=i;j<n;j++){
            sum+=arr[j];
            steps++;
            if(sum>best) best=sum;
        }
    }   
    return best;
}

// ---------------- Q3: O(n) Kadane ----------------
long long maxSubarrayLinear(const int arr[], int n, long long& steps) {
     long long best = arr[0],cur= arr[0];
    steps++;
    for(int i=1;i<n;i++){
        cur=(arr[i]>cur+arr[i])?
    arr[i]:cur+arr[i];
        if (cur>best) best = cur;
        steps++;
    }        
    return best;
}

// ---------------- Q4a ----------------
double timeAlgorithmMs(MaxSubarrayFn alg,const int arr[],int n,int repeats) {
    // TODO: time `repeats` calls with std::chrono::steady_clock,
    //       return the average time of ONE call in milliseconds.
   volatile long long sink=0;
    auto start=
std::chrono::steady_clock::now();
    for(int r=0;r<repeats;r++){
        long long steps=0;
        sink= alg(arr,n,steps);
    }
    auto end=  
std::chrono::steady_clock::now();
     std::chrono::duration<double,std::milli>total=end-start;   
    return total.count()/repeats;
}

// ---------------- Q4b ----------------
double estimateExponent(int n1, double t1, int n2, double t2) {
    return std::log(t2/t1)/std::log((double)n2/n1);
}

// ---------------- Q4c ----------------
std::string bigOFromExponent(double k) {
    long r=std::lround(k);
    if(r<=0)return"0(1)";
    if(r==1)return"0(1)";
    return "0(n^"+std::to_string(r)+")";
}



