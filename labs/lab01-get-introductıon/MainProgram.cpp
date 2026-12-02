#include <iostream>
#include "functions.hpp"
#include <stdexcept>
 
int sumArray(const int arr[], int n) {
    int sum = 0;
    for(int i=0; i<n; i++){
        sum += arr[i];
    }
    return sum;
}
int findMax(const int arr[], int n) {
    int maxValue = arr[0];
    for (int i=0; i<n; i++){
        if (arr[i]> maxValue){
            maxValue = arr[i];
        }
    }
    return maxValue;
} 
void reverseArray(int arr[], int n) {
    int left = 0;
    int right = n - 1;
    while (left < right) {
        int temp = arr[right];
        arr[right] = arr[left];
        arr[left] = temp;
        left++;
        right--;
    }
}

   //for(int i=0; i<n/2; i++){

       //int temp = arr[n - i - 1];

       //arr[n - i - 1] = arr[i];

       //arr[i] = temp;
 
bool isSorted(const int arr[], int n) {

   for (int i = 1; i < n; i++) {

       if (arr[i] < arr[i-1])

           return false;
   }
   return true;
} 
int countGreaterThanAverage(const int arr[], int n) {
    int sum = sumArray(arr, n);
    int count = 0;
    for(int i = 0; i<n; i++){
        if(arr[i]* n > sum) count++;
    }
    return count;
}
// int main() {
//     int arr[]={10,20,30,40,50};
//     int n = 5;
//     std::cout<<"Original Array"<<std::endl;
//     for(int i = 0; i < n; i++){
//         std::cout << arr[i] << " ";
//     }
//     std::cout << std::endl;
//     std::cout << isSorted(arr, n) << std::endl;
//     std::cout << sumArray(arr, n) << std::endl;
//     std::cout << findMax(arr, n) << std::endl;
//     reverseArray(arr, n);
//     std::cout << "Reverse Array" << std::endl;
//     for(int i=0; i<n; i++){
//         std::cout << arr[i] <<" ";
//     }
//     std::cout << std::endl;
//     std::cout << isSorted(arr, n) <<std::endl;
//     std::cout << countGreaterThanAverage(arr, n) << std::endl;
//     return 0;
// }
