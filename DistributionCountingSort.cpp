/*
This program sorts an array in increasing order using distribution counting sort.
This algorithm sort from a limited range.
The idea is to using simple mathematics, specifically statistics
by computing the frequency of each element in the array and then the cumulative frequency of each element
(distribution)
Name: Byron Cholo
Date: 4/08/2025

*/


#include <iostream>
#include <vector>
using namespace std;


vector<int> DistributionCountingSort(const vector<int>& A, int l, int u){
  // l  = lower bound & u = upper bound
  // Initialize the frequencies
  vector<int> D(u - l + 1, 0);
  for (int i = 0; i < D.size(); i++){
    D[i] = 0;
    }
  // compute the frequencies
  for (int i = 0; i< A.size(); i ++){
    D[A[i] - l] ++;
  }
  // reuse for distribution
  for  (int j = 1; j < D.size(); j++)
  {
    D[j] += D[j-1];
  }

  vector<int> S(A.size(),0);
  for (int k = A.size() -1; k >= 0; k--){
    int j = A[k] - l; // 
    S[D[j] - 1] = A[k]; // put the element in the sorted position
    D[j]--; // decrease the frequency
  }
  return S;
}


int main(){

  vector<int> A = {62,10, 1, 96, 27,1, 31,62, 0};
  cout << "Before sorting: "<< endl;
  for (int i = 0; i < A.size(); i++){
    cout << A[i] << " ";
  }
  cout << endl;

  auto S =DistributionCountingSort(A, 0, 96);

  cout << "After sorting: "<< endl;
  for (int i = 0; i < S.size(); i++){
    cout << S[i] << " ";
  }


  return 0;
}